#include "states/installing_state.h"
#include "core/state_machine.h"
#include "core/config.h"

namespace ota {

void InstallingState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Initializing ECU flashing...");
}

void InstallingState::do_action(OtaContext& ctx) {
    ctx.log("  [Install] Starting ECU firmware flashing...");
    
    // 从全局配置读取安装参数（由云端下发）
    const auto& cfg = OtaConfig::getInstance().installation;
    
    ctx.log("  [Install] Config: timeout=" + std::to_string(cfg.timeout_ms) + "ms, "
            "rollback=" + std::string(cfg.enable_rollback ? "enabled" : "disabled") + ", "
            "max_retry=" + std::to_string(cfg.max_retry_count));
    
    ctx.log("  [ECU] TCU: Flashing... 100% OK");
    ctx.log("  [ECU] MCU: Flashing... 100% OK");
    
    // 模拟安装完成（Step 5会用真实UDS通信替换）
    ctx.postEvent(Event::INSTALL_SUCCESS);
}

void InstallingState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::INSTALL_SUCCESS) {
        ctx.log("  [Transition] Installation successful, transitioning to DONE");
        ctx.transitionTo(event);
    } else if (event == Event::INSTALL_FAIL) {
        ctx.log("  [Transition] Installation failed, transitioning to ERROR");
        ctx.transitionTo(event);
    }
}

void InstallingState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving INSTALLING state");
}

} // namespace ota
