// ==================== 安装状态实现 ====================
// 职责：将固件刷写到各ECU，执行升级流程，处理可恢复性失败的内部重试
// 流程：INSTALLING → (安装成功) → DONE 或 (安装失败) → ROLLBACK
// 日志：记录每个ECU的安装进度、版本号、时间等
// 特殊：Retryable Fail在内部处理，不进入状态表

#include "include/states/installing_state.h"
#include "include/core/ota_context.h"
#include "include/core/policy_engine.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"
#include "include/models/install_policy.h"

namespace ota {

void InstallingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering INSTALLING state");
    ctx.setInstallProgress(0);
    ctx.setSubState(OtaSubState::ENTER_OTA_MODE);
}

void InstallingState::do_action(OtaContext& ctx) {
    ctx.logInfo("[INSTALLING::do_action] START - Using InstallPolicy");
    
    auto event_bus = ctx.getEventBus();
    auto policy_engine = std::make_unique<DefaultPolicyEngine>();
    
    // Get InstallPolicy from OtaContext (populated by CheckingState via Mapper)
    auto policy = ctx.getInstallPolicy();
    if(!policy) {
        ctx.logWarn("[INSTALLING::do_action] No InstallPolicy found, using defaults");
    } else {
        ctx.logDebug("[INSTALLING::do_action] InstallPolicy applied - installRetry=" + std::to_string(policy->getInstallRetryCount()) + " rollbackRetry=" + std::to_string(policy->getRollbackRetryCount()));
    }
    
    ctx.logInfo("Installing firmware...");
    auto task = ctx.getUpgradeTask();
    
    std::string task_status = task ? "NOT NULL" : "IS NULL";
    ctx.logInfo("Task status: " + task_status);
    
    if(!task) {
        ctx.logInfo("[ERROR] Task is null!");
        
        // 发布错误事件给EventBus（由ErrorListener的onInstallError处理转移）
        if (event_bus) {
            ota::InstallErrorEvent error_event;
            error_event.error_code = 3001;
            error_event.error_message = "UpgradeTask is null, cannot install";
            error_event.source = "INSTALLING";
            event_bus->publishInstallError(error_event);
        }
        return;
    }
    
    size_t ecu_count = task->ecu_list.size();
    ctx.logInfo("ECU list size = " + std::to_string(ecu_count));
    
    if(ecu_count == 0) {
        ctx.logInfo("[WARNING] ECU list is empty");
        
        // 发布错误事件给EventBus（由ErrorListener的onInstallError处理转移）
        if (event_bus) {
            ota::InstallErrorEvent error_event;
            error_event.error_code = 3002;
            error_event.error_message = "ECU list is empty, nothing to install";
            error_event.source = "INSTALLING";
            event_bus->publishInstallError(error_event);
        }
        return;
    }
    
    // ==================== ECU刷写带重试逻辑 ====================
    bool install_success = false;
    int max_retries = policy_engine->canRetryInstall(ctx, policy_engine->max_install_retry) ?
                      (policy_engine->max_install_retry - ctx.getInstallRetryCount()) : 0;
    
    ctx.logDebug("[INSTALLING::do_action] Max install retries: " + std::to_string(max_retries));
    
    while (ctx.getInstallRetryCount() <= max_retries) {
        ctx.logDebug("[INSTALLING::do_action] Install attempt: " + 
                    std::to_string(ctx.getInstallRetryCount() + 1) + "/" + 
                    std::to_string(max_retries + 1));
        
        // ==================== SubState: ENTER_OTA_MODE ====================
        ctx.setSubState(OtaSubState::ENTER_OTA_MODE);
        ctx.logInfo("[INSTALLING] SubState: Entering OTA mode...");
        ctx.setInstallProgress(10);
        ctx.setOverallProgress(70);
        utils::TimeUtil::sleep(200);
        ctx.logDebug("[INSTALLING] ✓ Entered OTA mode");
        
        // ==================== SubState: TRANSFER_IN_PROGRESS ====================
        bool transfer_success = true;
        for(size_t i = 0; i < ecu_count; ++i) {
            ctx.setSubState(OtaSubState::TRANSFER_IN_PROGRESS);
            ctx.logInfo("[INSTALLING] SubState: Transferring firmware for ECU " + std::to_string(i+1) + "/" + std::to_string(ecu_count));
            ctx.logInfo("  - Node ID: " + task->ecu_list[i].node_id);
            ctx.logInfo("  - Address: 0x" + std::to_string(task->ecu_list[i].address));
            
            for(int j = 0; j <= 50; j += 10) {
                ctx.setInstallProgress(10 + (50 * i / ecu_count) + (j * (50 / ecu_count) / 50));
                ctx.setOverallProgress(70 + (ctx.getInstallProgress() / 3));
                utils::TimeUtil::sleep(100);
            }
            
            ctx.logDebug("[INSTALLING] ✓ Transfer complete for ECU " + std::to_string(i+1));
        }
        
        if (!transfer_success) {
            ctx.logError("[INSTALLING] Transfer failed");
            ctx.incInstallRetryCount();
            if (ctx.getInstallRetryCount() <= max_retries) {
                ctx.logInfo("[INSTALLING] Retrying install... (" + 
                           std::to_string(ctx.getInstallRetryCount()) + "/" + 
                           std::to_string(max_retries) + ")");
                utils::TimeUtil::sleep(500);
                continue;
            } else {
                break;
            }
        }
        
        // ==================== SubState: ECU_FLASHING ====================
        ctx.setSubState(OtaSubState::ECU_FLASHING);
        ctx.logInfo("[INSTALLING] SubState: ECU flashing in progress...");
        for(int j = 0; j <= 30; j += 10) {
            ctx.setInstallProgress(60 + j);
            ctx.setOverallProgress(70 + (ctx.getInstallProgress() / 3));
            utils::TimeUtil::sleep(150);
        }
        ctx.logDebug("[INSTALLING] ✓ ECU flashing complete");
        
        // ==================== SubState: ECU_ACTIVATING ====================
        ctx.setSubState(OtaSubState::ECU_ACTIVATING);
        ctx.logInfo("[INSTALLING] SubState: ECU activating (restarting)...");
        utils::TimeUtil::sleep(200);
        ctx.setInstallProgress(95);
        ctx.setOverallProgress(95);
        ctx.logDebug("[INSTALLING] ✓ ECU activated");
        
        // 所有ECU刷写成功
        install_success = true;
        break;
    }
    
    if (!install_success) {
        ctx.logError("Installation failed after all retries");
        
        if (event_bus) {
            ota::InstallErrorEvent error_event;
            error_event.error_code = 3003;
            error_event.error_message = "ECU installation failed after retries";
            error_event.source = "INSTALLING";
            event_bus->publishInstallError(error_event);
        }
        
        ctx.postEvent(Event::INSTALL_FATAL_FAIL);
        return;
    }
    
    ctx.setOverallProgress(100);
    ctx.setInstallProgress(100);
    ctx.logInfo("Installation complete!");
    ctx.resetInstallRetryCount();  // 重置重试计数以便下一阶段使用
    ctx.logDebug("[INSTALLING::do_action] END - Publishing INSTALL_SUCCESS event");
    ctx.postEvent(Event::INSTALL_SUCCESS);
}

void InstallingState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::USER_CANCEL) {
        ctx.logInfo("INSTALLING: received USER_CANCEL, publishing INSTALL_FATAL_FAIL");
        ctx.postEvent(Event::INSTALL_FATAL_FAIL);
    } else if(event == Event::USER_PAUSE) {
        ctx.logInfo("INSTALLING: received USER_PAUSE");
        ctx.savePauseState(OtaMainState::INSTALLING, ctx.getSubState(),
                          PauseReason::USER_REQUEST);
    }
}

void InstallingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting INSTALLING state");
}

} // namespace ota
