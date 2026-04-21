// ==================== 回滚状态实现 ====================
// 职责：当升级失败时，将ECU恢复到升级前的版本
// 流程：ROLLBACK → (回滚成功) → DONE 或 (回滚失败) → ERROR
// 日志：记录每个ECU的回滚进度和验证结果

#include "include/states/rollback_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"

namespace ota {

void RollbackState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering ROLLBACK state");
}

void RollbackState::do_action(OtaContext& ctx) {
    ctx.logWarn("[ROLLBACK::do_action] START - Calling ExecutionService for rollback");
    
    // In Phase 1, this is a simulation. Phase 2 will call MockExecutionService::rollback()
    ctx.logDebug("[ROLLBACK::do_action] Simulating ECU rollback operations");
    
    auto task = ctx.getUpgradeTask();
    if(task && !task->ecu_list.empty()) {
        ctx.logInfo("[ROLLBACK::do_action] Rolling back " + std::to_string(task->ecu_list.size()) + " ECU(s)");
        for(size_t i = 0; i < task->ecu_list.size(); ++i) {
            ctx.logDebug("  [ROLLBACK] ECU " + std::to_string(i+1) + ": " + task->ecu_list[i].node_id + " rollback starting...");
            utils::TimeUtil::sleep(100);
            ctx.logDebug("  [ROLLBACK] ECU " + std::to_string(i+1) + ": rollback completed");
        }
    }
    
    ctx.logInfo("Rollback complete!");
    ctx.logDebug("[ROLLBACK::do_action] END - Transitioning to ROLLBACK_SUCCESS");
    ctx.transitionTo(Event::ROLLBACK_SUCCESS);
}

void RollbackState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::ROLLBACK_SUCCESS) ctx.transitionTo(Event::ROLLBACK_SUCCESS);
}

void RollbackState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting ROLLBACK state");
}

} // namespace ota
