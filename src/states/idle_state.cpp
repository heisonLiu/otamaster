// ==================== 空闲状态实现 ====================
// 职责：等待云端升级任务，处于低功耗监听模式
// 流程：IDLE → (收到PRECHECK_START事件) → CHECKING
// 日志：记录状态进入/退出和转移事件

#include "include/states/idle_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"

namespace ota {
void IdleState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering IDLE state");
    ctx.resetProgress();
    ctx.clearError();
}
void IdleState::do_action(OtaContext& ctx) {
    // IDLE 是纯粹的等待态，不自发任何事件
    // 升级触发必须来自外部：
    //   - 云端推送 → 外部代码调用 ctx.postEvent(START_UPGRADE)
    //   - 定时任务 → SCHEDULE_TRIGGERED 事件
    //   - Demo/测试  → main.cpp 显式 ctx.postEvent(START_UPGRADE)
    //
    // ⚠️  不要在这里 postEvent(START_UPGRADE)，否则 DONE→IDLE 后会死循环
    ctx.logInfo("IDLE: waiting for upgrade trigger (START_UPGRADE / SCHEDULE_TRIGGERED)");
    
    // 如果有 pending_download_confirm，说明上次超时回来，通知外部
    if (ctx.isPendingDownloadConfirm()) {
        ctx.logInfo("IDLE: pending_download_confirm=true, waiting for user re-confirm");
    }
    if (ctx.isPendingInstallConfirm()) {
        ctx.logInfo("IDLE: pending_install_confirm=true, waiting for user re-confirm");
    }
}

void IdleState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::USER_CANCEL) {
        ctx.logInfo("IDLE: received USER_CANCEL, ignoring (already idle)");
    }
}
void IdleState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting IDLE state");
}
} // namespace ota


