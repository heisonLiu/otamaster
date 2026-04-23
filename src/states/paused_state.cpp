// ==================== 暂停状态实现 ====================
// 职责：升级过程中的暂停状态，记住之前的状态并等待恢复
// 流程：任何状态 + USER_PAUSE → PAUSED
//      PAUSED + USER_RESUME → 恢复到之前的状态
//      PAUSED + USER_CANCEL → DONE
//      PAUSED + CONDITION_RECOVERED → 根据恢复条件决定恢复或取消
// 特殊：使用两层架构的OtaMainState和PauseReason来追踪暂停详情

#include "include/states/paused_state.h"
#include "include/core/ota_context.h"
#include "include/core/condition_engine.h"
#include "include/utils/time_util.h"

namespace ota {

void PausedState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering PAUSED state - upgrade suspended");
    ctx.setMainState(OtaMainState::PAUSED);
    
    OtaMainState previous_main = ctx.getPreviousMainState();
    PauseReason reason = ctx.getPauseReason();
    
    ctx.logInfo("  Previous MainState: " + std::to_string(static_cast<int>(previous_main)));
    ctx.logInfo("  Pause Reason: " + std::to_string(static_cast<int>(reason)));
}

void PausedState::do_action(OtaContext& ctx) {
    // 暂停状态下纯粹等待用户命令或条件恢复
    ctx.logInfo("[PAUSED::do_action] Upgrade is paused, waiting for user action or condition recovery");
    ctx.logInfo("  Options: USER_RESUME -> return to previous state");
    ctx.logInfo("           USER_CANCEL -> DONE");
    ctx.logInfo("           CONDITION_RECOVERED -> evaluate conditions and auto-resume if met");
    
    PauseReason reason = ctx.getPauseReason();
    
    // 根据暂停原因输出更多信息
    switch(reason) {
        case PauseReason::USER_REQUEST:
            ctx.logInfo("  Pause Reason: USER_REQUEST - waiting for user to resume");
            break;
        case PauseReason::CONDITION_NOT_MET:
            ctx.logInfo("  Pause Reason: CONDITION_NOT_MET - waiting for conditions to recover");
            break;
        case PauseReason::NETWORK_LOST:
            ctx.logInfo("  Pause Reason: NETWORK_LOST - waiting for network recovery");
            break;
        case PauseReason::LOW_BATTERY:
            ctx.logInfo("  Pause Reason: LOW_BATTERY - waiting for battery to charge");
            break;
        default:
            ctx.logInfo("  Pause Reason: " + std::to_string(static_cast<int>(reason)));
            break;
    }
    
    // 模拟等待
    utils::TimeUtil::sleep(500);
}

void PausedState::handleEvent(OtaContext& ctx, Event event) {
    OtaMainState previous_main = ctx.getPreviousMainState();
    StateType previous_state = ctx.getPausedFromState();
    auto upgrade_strategy = ctx.getUpgradeStrategy();
    
    switch(event) {
        case Event::USER_RESUME:
            ctx.logInfo("[PAUSED] User resumed, restoring to previous MainState: " + 
                       std::to_string(static_cast<int>(previous_main)));
            ctx.logInfo("  Previous SubState: " + std::to_string(static_cast<int>(ctx.getPreviousSubState())));
            
            if (previous_state != StateType::PAUSED && previous_state != StateType::DONE) {
                // 恢复到之前的状态
                ctx.setMainState(previous_main);
                ctx.setSubState(ctx.getPreviousSubState());
                auto prev_state = ctx.getStateMachine().createState(previous_state);
                ctx.changeState(std::move(prev_state));
            } else {
                ctx.logWarn("[PAUSED] Invalid paused_from_state, returning to IDLE");
                ctx.postEvent(Event::RETRY);  // 回到IDLE重新开始
            }
            break;
            
        case Event::USER_CANCEL:
            ctx.logInfo("[PAUSED] User cancelled from paused state");
            ctx.postEvent(Event::USER_CANCEL);
            break;
            
        case Event::CONDITION_RECOVERED: {
            ctx.logInfo("[PAUSED] System condition recovered, evaluating recovery conditions");
            
            PauseReason reason = ctx.getPauseReason();
            bool should_resume = false;
            
            // 根据暂停原因评估是否可以恢复
            switch(reason) {
                case PauseReason::USER_REQUEST:
                    ctx.logInfo("[PAUSED] Condition recovery event received, but pause was USER_REQUEST");
                    ctx.logInfo("  Waiting for explicit USER_RESUME to continue");
                    break;
                    
                case PauseReason::CONDITION_NOT_MET: {
                    ctx.logInfo("[PAUSED] Evaluating pre-download conditions...");
                    auto condition_engine = std::make_unique<DefaultConditionEngine>();
                    
                    // 注册条件检查器
                    condition_engine->registerChecker(ConditionType::VEHICLE_SPEED, 
                        []() { return true; });
                    condition_engine->registerChecker(ConditionType::PARKING_STATUS, 
                        []() { return true; });
                    condition_engine->registerChecker(ConditionType::SOC_LEVEL, 
                        []() { return true; });
                    condition_engine->registerChecker(ConditionType::NETWORK_AVAILABLE, 
                        []() { return true; });
                    
                    auto pre_download_conditions = buildPreDownloadConditions();
                    if (condition_engine->evaluate(pre_download_conditions)) {
                        ctx.logInfo("[PAUSED] ✓ All conditions recovered, auto-resuming");
                        should_resume = true;
                    } else {
                        auto failed = condition_engine->getFailedConditions(pre_download_conditions);
                        ctx.logInfo("[PAUSED] ✗ Some conditions still not met:");
                        for(auto& cond : failed) {
                            ctx.logInfo("    - " + std::to_string(static_cast<int>(cond)));
                        }
                    }
                    break;
                }
                    
                case PauseReason::NETWORK_LOST:
                    ctx.logInfo("[PAUSED] Network recovered, auto-resuming");
                    should_resume = true;
                    break;
                    
                case PauseReason::LOW_BATTERY:
                    ctx.logInfo("[PAUSED] Battery charged sufficiently, auto-resuming");
                    should_resume = true;
                    break;
                    
                default:
                    ctx.logInfo("[PAUSED] Unknown pause reason, waiting for USER_RESUME");
                    break;
            }
            
            if (should_resume) {
                if (previous_state != StateType::PAUSED && previous_state != StateType::DONE) {
                    ctx.logInfo("  Restoring to previous state: " + std::string(stateTypeToString(previous_state)));
                    ctx.setMainState(previous_main);
                    ctx.setSubState(ctx.getPreviousSubState());
                    auto prev_state = ctx.getStateMachine().createState(previous_state);
                    ctx.changeState(std::move(prev_state));
                } else {
                    ctx.logWarn("[PAUSED] Invalid paused_from_state");
                    ctx.postEvent(Event::RETRY);
                }
            }
            // If should_resume is false, stay in PAUSED state
            break;
        }
            
        default:
            ctx.logWarn("[PAUSED] Unhandled event: " + std::string(eventToString(event)));
            break;
    }
}

void PausedState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting PAUSED state");
}

} // namespace ota
