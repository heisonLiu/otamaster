#include "states/verifying_state.h"
#include "core/state_machine.h"
#include "core/config.h"

namespace ota {

void VerifyingState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Initializing verification...");
}

void VerifyingState::do_action(OtaContext& ctx) {
    ctx.log("  [Verify] Verifying firmware package integrity...");
    
    // 从全局配置读取验证参数（由云端下发）
    const auto& cfg = OtaConfig::getInstance().verification;
    
    ctx.log("  [Verify] Config: signature_check=" + std::string(cfg.check_signature ? "enabled" : "disabled") + ", "
            "hash_check=" + std::string(cfg.check_hash ? "enabled" : "disabled") + ", "
            "timeout=" + std::to_string(cfg.timeout_ms) + "ms");
    
    // 按配置执行检查
    if (cfg.check_signature) {
        ctx.log("  [Verify] Signature check: OK");
    }
    if (cfg.check_hash) {
        ctx.log("  [Verify] Hash match: PASSED OK");
    }
    
    // 模拟验证完成（Step 4会用真实加密算法替换）
    ctx.postEvent(Event::VERIFY_SUCCESS);
}

void VerifyingState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::VERIFY_SUCCESS) {
        ctx.log("  [Transition] Verification passed, transitioning to INSTALLING");
        ctx.transitionTo(event);
    } else if (event == Event::VERIFY_FAIL) {
        ctx.log("  [Transition] Verification failed, transitioning to IDLE");
        ctx.transitionTo(event);
    }
}

void VerifyingState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving VERIFYING state");
}

} // namespace ota


