// ==================== 错误状态实现 ====================
// 职责：升级过程中发生严重错误，等待用户决策
// 流程：ERROR → (用户重试) → IDLE 或 (用户取消) → DONE
// 日志：记录错误信息、重试次数等

#include "include/states/error_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"

namespace ota {
void ErrorState::onEntry(OtaContext& ctx) {
    ctx.logError("Entering ERROR state");
    ctx.logError("Error: " + ctx.getLastErrorMessage());
}
void ErrorState::do_action(OtaContext& ctx) {
    auto event_bus = ctx.getEventBus();
    
    if(ctx.canRetry()) {
        ctx.incrementRetryCount();
        ctx.logInfo("Retrying... (attempt " + std::to_string(ctx.getRetryCount()) + ")");
        utils::TimeUtil::sleep(2000);
        // 发布重试事件
        ctx.postEvent(Event::RETRY);
    } else {
        ctx.logError("Max retries exceeded, cannot continue");
        
        // 无法重试，发布取消事件
        ctx.postEvent(Event::USER_CANCEL);
    }
}

void ErrorState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::RETRY) {
        ctx.logInfo("ERROR: USER requested RETRY");
        ctx.clearError();
        ctx.postEvent(Event::RETRY);
    } else if(event == Event::USER_CANCEL) {
        ctx.logInfo("ERROR: USER requested CANCEL");
        ctx.postEvent(Event::USER_CANCEL);
    }
}
void ErrorState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting ERROR state");
}
} // namespace ota
