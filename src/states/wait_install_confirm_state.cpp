// ==================== 等待安装确认状态实现 ====================

#include "include/states/wait_install_confirm_state.h"
#include "include/core/ota_context.h"
#include "include/models/upgrade_strategy.h"
#include "include/utils/time_util.h"

namespace ota {

void WaitInstallConfirmState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering WAIT_INSTALL_CONFIRM state - waiting for user confirmation");
}

void WaitInstallConfirmState::do_action(OtaContext& ctx) {
    auto upgrade_strategy = ctx.getUpgradeStrategy();
    
    // 检查是否需要自动确认安装
    if (upgrade_strategy && upgrade_strategy->getAutoInstall()) {
        ctx.logInfo("[WAIT_INSTALL_CONFIRM::do_action] UpgradeStrategy: auto_install=true");
        ctx.logInfo("  Auto-confirming install, publishing USER_CONFIRM_INSTALL");
        ctx.postEvent(Event::USER_CONFIRM_INSTALL);
        return;
    }
    
    // 此状态纯粹等待用户交互，不执行任何业务逻辑
    ctx.logInfo("[WAIT_INSTALL_CONFIRM::do_action] Waiting for user confirmation to install firmware");
    ctx.logInfo("  Options: USER_CONFIRM_INSTALL -> INSTALLING");
    ctx.logInfo("           USER_CANCEL_AT_INSTALL_WAIT -> DONE");
    ctx.logInfo("           INSTALL_CONFIRM_TIMEOUT (if timeout > 0) -> depends on strategy");
    
    // 模拟等待
    utils::TimeUtil::sleep(500);
}

void WaitInstallConfirmState::handleEvent(OtaContext& ctx, Event event) {
    switch(event) {
        case Event::USER_CONFIRM_INSTALL:
            // 状态机直接进行 INSTALLING 转换，handleEvent 不会被调用
            ctx.logInfo("[WAIT_INSTALL_CONFIRM] Install confirmed (handled by state machine)");
            break;
            
        case Event::INSTALL_CONFIRM_TIMEOUT:
            ctx.logInfo("[WAIT_INSTALL_CONFIRM] Install confirmation timeout, publishing USER_CANCEL");
            ctx.postEvent(Event::USER_CANCEL);
            break;
            
        case Event::USER_PAUSE:
            ctx.logInfo("[WAIT_INSTALL_CONFIRM] User paused, publishing USER_PAUSE (store in paused_from)");
            ctx.setPausedFromState(StateType::WAIT_INSTALL_CONFIRM);
            ctx.postEvent(Event::USER_PAUSE);
            break;
            
        default:
            ctx.logWarn("[WAIT_INSTALL_CONFIRM] Unhandled event: " + std::string(eventToString(event)));
            break;
    }
}

void WaitInstallConfirmState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting WAIT_INSTALL_CONFIRM state");
}

} // namespace ota
