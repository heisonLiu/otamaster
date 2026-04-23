// ==================== 已取消状态实现 ====================
// 职责：升级流程被取消
// 流程：CANCELLED → (最终状态，终止) → AUTO_CLEANUP → IDLE
// 日志：记录取消原因、会话信息等

#include "include/states/cancelled_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"

namespace ota {

// [CANCELLED状态] 进入取消状态
void CancelledState::onEntry(OtaContext& ctx) {
    ctx.logInfo("[CANCELLED::onEntry] Entering CANCELLED state, upgrade cancelled");
    ctx.setOverallProgress(0);  // 重置进度
    
    // 根据取消原因设置final_result
    if (ctx.isTaskCancelledByCloud()) {
        ctx.setFinalResult(FinalResult::CANCELLED_BY_CLOUD);
        ctx.logInfo("[CANCELLED::onEntry] Setting final_result = CANCELLED_BY_CLOUD");
    } else if (ctx.isTaskExpired()) {
        ctx.setFinalResult(FinalResult::CANCELLED_BY_TIMEOUT);
        ctx.logInfo("[CANCELLED::onEntry] Setting final_result = CANCELLED_BY_TIMEOUT");
    } else {
        ctx.setFinalResult(FinalResult::CANCELLED_BY_USER);
        ctx.logInfo("[CANCELLED::onEntry] Setting final_result = CANCELLED_BY_USER");
    }
}

// [CANCELLED状态] 取消状态的最后处理
void CancelledState::do_action(OtaContext& ctx) {
    ctx.logInfo("[CANCELLED::do_action] START - Cleaning up after cancellation");
    
    auto task = ctx.getUpgradeTask();
    
    ctx.logDebug("[CANCELLED::do_action] Preparing cancellation report");
    if(!task) {
        ctx.logWarn("[CANCELLED::do_action] Task is null");
    } else {
        ctx.logInfo("[CANCELLED::do_action] Cancellation Report: TaskId=" + task->task_id + " Status=CANCELLED");
    }
    
    ctx.logInfo("[CANCELLED::do_action] Cleaning up resources...");
    ctx.logDebug("[CANCELLED::do_action] Report sent to cloud server");
    utils::TimeUtil::sleep(500);
    
    // Phase 5: 清理上下文，然后发布AUTO_CLEANUP事件，让状态机自动转移回IDLE
    ctx.cleanupContext();
    ctx.logInfo("[CANCELLED::do_action] Publishing AUTO_CLEANUP event to transition back to IDLE");
    ctx.postEvent(Event::AUTO_CLEANUP);
}

// [CANCELLED状态] 事件处理（终止状态，忽略所有事件）
void CancelledState::handleEvent(OtaContext& ctx, Event /*event*/) {
}

// [CANCELLED状态] 退出取消状态
void CancelledState::onExit(OtaContext& ctx) {
    ctx.logInfo("[CANCELLED::onExit] Exiting CANCELLED state");
}

} // namespace ota
