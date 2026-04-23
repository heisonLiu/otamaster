// ==================== 回滚状态实现 ====================
// 职责：当升级失败时，将ECU恢复到升级前的版本
// 流程：ROLLBACK → (回滚成功) → DONE 或 (回滚失败) → ERROR
// 日志：记录每个ECU的回滚进度和验证结果

#include "include/states/rollback_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"

namespace ota {

void RollbackState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering ROLLBACK state");
}

void RollbackState::do_action(OtaContext& ctx) {
    ctx.logWarn("[ROLLBACK::do_action] START - Calling ExecutionService for rollback");
    
    auto event_bus = ctx.getEventBus();
    
    // In Phase 1, this is a simulation. Phase 2 will call MockExecutionService::rollback()
    ctx.logDebug("[ROLLBACK::do_action] Simulating ECU rollback operations");
    
    auto task = ctx.getUpgradeTask();
    if(!task) {
        ctx.logError("[ROLLBACK::do_action] UpgradeTask is null, cannot perform rollback");
        
        // 发布通用错误事件给EventBus（由ErrorListener决定转移）
        if (event_bus) {
            ota::ErrorEvent error_event;
            error_event.error_code = 5001;
            error_event.error_message = "UpgradeTask is null during rollback";
            error_event.source = "ROLLBACK";
            event_bus->publishGenericError(error_event);
        }
        return;
    }
    
    if(task->ecu_list.empty()) {
        ctx.logWarn("[ROLLBACK::do_action] ECU list is empty, no rollback needed");
        
        // 发布通用错误事件（由ErrorListener决定转移）
        if (event_bus) {
            ota::ErrorEvent error_event;
            error_event.error_code = 5002;
            error_event.error_message = "ECU list is empty, no rollback operations";
            error_event.source = "ROLLBACK";
            event_bus->publishGenericError(error_event);
        }
        return;
    }
    
    ctx.logInfo("[ROLLBACK::do_action] Rolling back " + std::to_string(task->ecu_list.size()) + " ECU(s)");
    for(size_t i = 0; i < task->ecu_list.size(); ++i) {
        ctx.logDebug("  [ROLLBACK] ECU " + std::to_string(i+1) + ": " + task->ecu_list[i].node_id + " rollback starting...");
        utils::TimeUtil::sleep(100);
        ctx.logDebug("  [ROLLBACK] ECU " + std::to_string(i+1) + ": rollback completed");
    }
    
    ctx.logInfo("Rollback complete!");
    ctx.logDebug("[ROLLBACK::do_action] END - Publishing ROLLBACK_SUCCESS event");
    ctx.postEvent(Event::ROLLBACK_SUCCESS);
}

void RollbackState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::USER_CANCEL) {
        ctx.logInfo("ROLLBACK: received USER_CANCEL");
        // Continue with rollback, cannot cancel
    }
}

void RollbackState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting ROLLBACK state");
}

} // namespace ota
