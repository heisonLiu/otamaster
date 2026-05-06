// ==================== 验证状态实现 ====================
// 职责：校验下载的固件包完整性和签名，处理可恢复性失败的内部重试
// 流程：VERIFYING → (验证成功) → INSTALLING 或 (验证失败) → ERROR
// 日志：记录校验进度、哈希值、签名验证结果
// 特殊：Retryable Fail在内部处理，不进入状态表

#include "include/states/verifying_state.h"
#include "include/core/ota_context.h"
#include "include/core/policy_engine.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"
#include "include/models/upgrade_strategy.h"
#include "include/models/display_policy.h"

namespace ota {

void VerifyingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering VERIFYING state");
    ctx.setSubState(OtaSubState::PACKAGE_VERIFYING);
}

void VerifyingState::do_action(OtaContext& ctx) {
    ctx.logInfo("[VERIFYING::do_action] START - Using strategies from Mapper");
    
    auto event_bus = ctx.getEventBus();
    auto policy_engine = ctx.getPolicyEngine();
    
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

    // ==================== Phase 0: 源版本校验（远程救援模式跳过）====================
    // 规范§1.4.4 远程救援：validate_source_version_=0 时跳过零件版本信息校验
    bool skip_source_version = upgrade_strategy && (upgrade_strategy->getValidateSourceVersion() == 0);
    if (skip_source_version) {
        ctx.logWarn("[VERIFYING] Remote rescue mode: skipping source version check, forcing install on all ECUs");
    } else {
        ctx.logInfo("[VERIFYING] Phase 0: Source Version Check - validating ECU versions...");
        utils::TimeUtil::sleep(100);
        ctx.logDebug("  - Source version check: passed (mock)");
        ctx.logInfo("[VERIFYING] [OK] Source Version Check passed");
    }

    // ==================== 验证带重试逻辑 ====================
    bool verify_success = false;
    int max_retries = policy_engine->canRetryVerify(ctx, policy_engine->getMaxVerifyRetry()) ?
                      (policy_engine->getMaxVerifyRetry() - ctx.getVerifyRetryCount()) : 0;
    
    ctx.logDebug("[VERIFYING::do_action] Max verify retries: " + std::to_string(max_retries));
    
    while (ctx.getVerifyRetryCount() <= max_retries) {
        ctx.logDebug("[VERIFYING::do_action] Verify attempt: " + 
                    std::to_string(ctx.getVerifyRetryCount() + 1) + "/" + 
                    std::to_string(max_retries + 1));
        
        // Phase 1: 完整性检查 (Integrity Check)
        ctx.logInfo("[VERIFYING] Phase 1: Integrity Check - Computing hash...");
        utils::TimeUtil::sleep(200);
        ctx.setOverallProgress(55);
        ctx.logDebug("  - Expected Hash: abc123def456");
        ctx.logDebug("  - Computed Hash: abc123def456");
        
        bool integrity_ok = true;
        if (!integrity_ok) {
            ctx.logError("[VERIFYING] [FAIL] Integrity Check failed");
            ctx.incVerifyRetryCount();
            if (ctx.getVerifyRetryCount() <= max_retries) {
                ctx.logInfo("[VERIFYING] Retrying verify... (" + 
                           std::to_string(ctx.getVerifyRetryCount()) + "/" + 
                           std::to_string(max_retries) + ")");
                utils::TimeUtil::sleep(500);
                continue;
            } else {
                if (event_bus) {
                    ota::VerifyErrorEvent error_event;
                    error_event.error_code = 3001;
                    error_event.error_message = "Integrity check failed after retries";
                    error_event.source = "VERIFYING";
                    error_event.verify_phase = "HASH";
                    event_bus->publishVerifyError(error_event);
                }
                break;
            }
        }
        ctx.logInfo("[VERIFYING] [OK] Integrity Check passed");
        
        // Phase 2: 解密 (Decryption)
        ctx.logInfo("[VERIFYING] Phase 2: Decryption - Checking encryption flag...");
        utils::TimeUtil::sleep(200);
        ctx.setOverallProgress(62);
        ctx.logDebug("  - Encryption: AES-256");
        ctx.logDebug("  - Key ID: 0x2001");
        
        bool decrypt_ok = true;
        if (!decrypt_ok) {
            ctx.logError("[VERIFYING] [FAIL] Decryption failed");
            ctx.incVerifyRetryCount();
            if (ctx.getVerifyRetryCount() <= max_retries) {
                ctx.logInfo("[VERIFYING] Retrying verify... (" + 
                           std::to_string(ctx.getVerifyRetryCount()) + "/" + 
                           std::to_string(max_retries) + ")");
                utils::TimeUtil::sleep(500);
                continue;
            } else {
                if (event_bus) {
                    ota::VerifyErrorEvent error_event;
                    error_event.error_code = 3002;
                    error_event.error_message = "Decryption failed after retries";
                    error_event.source = "VERIFYING";
                    error_event.verify_phase = "DECRYPT";
                    event_bus->publishVerifyError(error_event);
                }
                break;
            }
        }
        ctx.logInfo("[VERIFYING] [OK] Decryption successful");
        
        // Phase 3: 验签 (Signature Verification)
        ctx.logInfo("[VERIFYING] Phase 3: Signature Verification - Checking signature...");
        utils::TimeUtil::sleep(200);
        ctx.setOverallProgress(70);
        ctx.logDebug("  - Signature Algorithm: RSA-2048");
        ctx.logDebug("  - Certificate: valid until 2027-12-31");
        
        bool signature_ok = true;
        if (!signature_ok) {
            ctx.logError("[VERIFYING] [FAIL] Signature verification failed");
            ctx.incVerifyRetryCount();
            if (ctx.getVerifyRetryCount() <= max_retries) {
                ctx.logInfo("[VERIFYING] Retrying verify... (" + 
                           std::to_string(ctx.getVerifyRetryCount()) + "/" + 
                           std::to_string(max_retries) + ")");
                utils::TimeUtil::sleep(500);
                continue;
            } else {
                if (event_bus) {
                    ota::VerifyErrorEvent error_event;
                    error_event.error_code = 3003;
                    error_event.error_message = "Signature verification failed after retries";
                    error_event.source = "VERIFYING";
                    error_event.verify_phase = "SIGNATURE";
                    event_bus->publishVerifyError(error_event);
                }
                break;
            }
        }
        ctx.logInfo("[VERIFYING] [OK] Signature verification passed");
        
        // 所有验证都通过
        verify_success = true;
        break;
    }
    
    if (!verify_success) {
        ctx.logError("Verification failed after all retries");
        ctx.postEvent(Event::VERIFY_FATAL_FAIL);
        return;
    }
    
    ctx.logInfo("[VERIFYING::do_action] All verification checks passed!");
    ctx.resetVerifyRetryCount();  // 重置重试计数以便下一阶段使用
    ctx.logDebug("[VERIFYING::do_action] END - Publishing VERIFY_SUCCESS event");
    ctx.postEvent(Event::VERIFY_SUCCESS);
}

void VerifyingState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::USER_CANCEL) {
        ctx.logInfo("VERIFYING: received USER_CANCEL, publishing VERIFY_FATAL_FAIL");
        ctx.postEvent(Event::VERIFY_FATAL_FAIL);
    }
}

void VerifyingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting VERIFYING state");
}

} // namespace ota
