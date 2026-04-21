// ==================== 空闲状态实现 ====================
// 职责：等待云端升级任务，处于低功耗监听模式
// 流程：IDLE → (收到PRECHECK_START事件) → CHECKING
// 日志：记录状态进入/退出和转移事件

#include "include/states/idle_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"

namespace ota {
void IdleState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering IDLE state");
    ctx.resetProgress();
    ctx.clearError();
}
void IdleState::do_action(OtaContext& ctx) {
    ctx.logInfo("IDLE: waiting for trigger...");
    utils::TimeUtil::sleep(500);
    ctx.transitionTo(Event::PRECHECK_START);
}
void IdleState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::PRECHECK_START) ctx.transitionTo(Event::PRECHECK_START);
}
void IdleState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting IDLE state");
}
} // namespace ota


