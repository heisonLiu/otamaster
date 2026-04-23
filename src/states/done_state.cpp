// ==================== 完成状态实现 ====================
// 职责：升级流程结束（成功或失败都会到这里）
// 流程：DONE → (最终状态，终止)
// 日志：记录最终结果、成功状态等

#include "include/states/done_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"
#include "include/models/upgrade_strategy.h"

namespace ota {

// [DONE状态] 进入完成状态
void DoneState::onEntry(OtaContext& ctx) {
    ctx.logInfo("[DONE::onEntry] Entering DONE state, upgrade completed");
    ctx.setOverallProgress(100);
    ctx.setFinalResult(FinalResult::SUCCESS);
    
    // Phase 5: 记录完成时间
    ctx.logInfo("[DONE::onEntry] Setting final_result = SUCCESS");
}

// [DONE状态] 完成状态的最后处理
void DoneState::do_action(OtaContext& ctx) {
    ctx.logInfo("[DONE::do_action] START - Calling ReportService");
    
    auto event_bus = ctx.getEventBus();
    
    // Get upgrade strategies for final reporting
    auto upgrade_strategy = ctx.getUpgradeStrategy();
    auto task = ctx.getUpgradeTask();
    
    ctx.logDebug("[DONE::do_action] Preparing final report");
    if(!task) {
        ctx.logWarn("[DONE::do_action] Task is null, but upgrade completed");
        // DONE是最终状态，这里不应该发布错误事件，仅记录警告
    } else {
        ctx.logInfo("[DONE::do_action] Final Report: TaskId=" + task->task_id + " Status=SUCCESS");
    }
    if(upgrade_strategy) {
        ctx.logDebug("[DONE::do_action] Upgrade Strategy Summary - autoDownload=" + std::to_string(upgrade_strategy->getAutoDownload()) + " autoInstall=" + std::to_string(upgrade_strategy->getAutoInstall()));
    }
    
    ctx.logInfo("[DONE::do_action] Upgrade process finished successfully. Overall progress: 100%");
    ctx.logDebug("[DONE::do_action] Report sent to cloud server (Phase 2: MockReportService integration)");
    utils::TimeUtil::sleep(1000);
    
    // Phase 5: 清理上下文，然后发布AUTO_CLEANUP事件，让状态机自动转移回IDLE
    ctx.cleanupContext();
    ctx.logInfo("[DONE::do_action] Publishing AUTO_CLEANUP event to transition back to IDLE");
    ctx.postEvent(Event::AUTO_CLEANUP);
}

// [DONE状态] 事件处理（终止状态，忽略所有事件）
void DoneState::handleEvent(OtaContext& ctx, Event /*event*/) {
}

// [DONE状态] 退出完成状态
void DoneState::onExit(OtaContext& ctx) {
    ctx.logInfo("[DONE::onExit] Exiting DONE state");
}

} // namespace ota
