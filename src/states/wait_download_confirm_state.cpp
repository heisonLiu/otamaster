// ==================== 等待下载确认状态实现 ====================

#include "include/states/wait_download_confirm_state.h"
#include "include/core/ota_context.h"
#include "include/models/upgrade_strategy.h"
#include "include/utils/time_util.h"

namespace ota {

void WaitDownloadConfirmState::onEntry(OtaContext& ctx) {
    std::cout << "\n===== [WAIT_DOWNLOAD_CONFIRM] ENTERING STATE =====\n" << std::endl;
    ctx.logInfo("Entering WAIT_DOWNLOAD_CONFIRM state - waiting for user confirmation");
    std::cout << "===== [WAIT_DOWNLOAD_CONFIRM] ENTRY COMPLETE =====\n" << std::endl;
}

void WaitDownloadConfirmState::do_action(OtaContext& ctx) {
    auto upgrade_strategy = ctx.getUpgradeStrategy();
    
    // 检查是否需要自动确认下载
    if (upgrade_strategy && upgrade_strategy->getAutoDownload()) {
        ctx.logInfo("[WAIT_DOWNLOAD_CONFIRM::do_action] UpgradeStrategy: auto_download=true");
        ctx.logInfo("  Auto-confirming download, publishing USER_CONFIRM_DOWNLOAD");
        ctx.postEvent(Event::USER_CONFIRM_DOWNLOAD);
        return;
    }
    
    // 此状态纯粹等待用户交互，不执行任何业务逻辑
    // 只在handleEvent()中处理用户事件
    ctx.logInfo("[WAIT_DOWNLOAD_CONFIRM::do_action] Waiting for user confirmation to download firmware");
    ctx.logInfo("  Options: USER_CONFIRM_DOWNLOAD -> DOWNLOADING");
    ctx.logInfo("           USER_CANCEL_AT_DOWNLOAD_WAIT -> DONE");
    ctx.logInfo("           DOWNLOAD_CONFIRM_TIMEOUT (if timeout > 0) -> depends on strategy");
    
    // 模拟等待（实际应该阻塞在UI等待用户操作）
    utils::TimeUtil::sleep(500);
}

void WaitDownloadConfirmState::handleEvent(OtaContext& ctx, Event event) {
    auto event_bus = ctx.getEventBus();
    
    switch(event) {
        case Event::USER_CONFIRM_DOWNLOAD:
            // 状态机直接进行 DOWNLOADING 转换，handleEvent 不会被调用
            ctx.logInfo("[WAIT_DOWNLOAD_CONFIRM] Download confirmed (handled by state machine)");
            break;
            
        case Event::USER_CANCEL:
            ctx.logInfo("[WAIT_DOWNLOAD_CONFIRM] User cancelled");
            break;
            
        default:
            ctx.logWarn("[WAIT_DOWNLOAD_CONFIRM] Unhandled event: " + std::string(eventToString(event)));
            break;
    }
}

void WaitDownloadConfirmState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting WAIT_DOWNLOAD_CONFIRM state");
}

} // namespace ota
