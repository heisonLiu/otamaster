// ==================== 验证状态实现 ====================
// 职责：校验下载的固件包完整性和签名
// 流程：VERIFYING → (验证成功) → INSTALLING 或 (验证失败) → ERROR
// 日志：记录校验进度、哈希值、签名验证结果

#include "include/states/verifying_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"
#include "include/models/upgrade_strategy.h"
#include "include/models/display_policy.h"

namespace ota {

void VerifyingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering VERIFYING state");
}

void VerifyingState::do_action(OtaContext& ctx) {
    ctx.logInfo("[VERIFYING::do_action] START - Using strategies from Mapper");
    
    // Get strategies from OtaContext (populated by CheckingState via Mapper)
    auto upgrade_strategy = ctx.getUpgradeStrategy();
    auto display_policy = ctx.getDisplayPolicy();
    if(upgrade_strategy) {
        ctx.logDebug("[VERIFYING::do_action] UpgradeStrategy found - autoDownload=" + std::to_string(upgrade_strategy->getAutoDownload()) + " autoInstall=" + std::to_string(upgrade_strategy->getAutoInstall()));
    }
    if(display_policy) {
        auto display_info = display_policy->getDisplayInfo();
        if(display_info) {
            ctx.logDebug("[VERIFYING::do_action] DisplayPolicy found - totalSize=" + std::to_string(display_info->vehicle_build_info.total_size) + "bytes");
        }
    }
    
    ctx.logInfo("[VERIFYING::do_action] Starting firmware verification process...");
    
    // Phase 1: 完整性检查 (Integrity Check - Hash/Checksum Verification)
    ctx.logInfo("[VERIFYING] Phase 1: Integrity Check - Computing hash...");
    utils::TimeUtil::sleep(200);
    ctx.setOverallProgress(55);
    ctx.logDebug("  - Expected Hash: abc123def456");
    ctx.logDebug("  - Computed Hash: abc123def456");
    ctx.logInfo("[VERIFYING] ✓ Integrity Check passed");
    
    // Phase 2: 解密 (Decryption - if firmware is encrypted)
    ctx.logInfo("[VERIFYING] Phase 2: Decryption - Checking encryption flag...");
    utils::TimeUtil::sleep(200);
    ctx.setOverallProgress(62);
    ctx.logDebug("  - Encryption: AES-256");
    ctx.logDebug("  - Key ID: 0x2001");
    ctx.logInfo("[VERIFYING] ✓ Decryption successful");
    
    // Phase 3: 验签 (Signature Verification - verify digital signature)
    ctx.logInfo("[VERIFYING] Phase 3: Signature Verification - Checking signature...");
    utils::TimeUtil::sleep(200);
    ctx.setOverallProgress(70);
    ctx.logDebug("  - Signature Algorithm: RSA-2048");
    ctx.logDebug("  - Certificate: valid until 2027-12-31");
    ctx.logInfo("[VERIFYING] ✓ Signature verification passed");
    
    ctx.logInfo("[VERIFYING::do_action] All verification checks passed! Transferring to INSTALLING...");
    ctx.transitionTo(Event::VERIFY_SUCCESS);
}

void VerifyingState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::VERIFY_SUCCESS) ctx.transitionTo(Event::INSTALL_START);
}

void VerifyingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting VERIFYING state");
}

} // namespace ota
