// ==================== 模拟升级引擎实现 ====================
// 职责：模拟升级策略的解析过程
// 用途：Phase 1测试，使用Mapper转换DTO到业务模型
// 日志：记录每个策略的解析结果和关键参数

#include "include/services/mock/mock_upgrade_engine.h"
#include "include/dto/mapper/versioned_mapper.h"
#include "include/utils/logger.h"

namespace ota {

std::shared_ptr<UpgradeStrategy> MockUpgradeEngine::parseUpgradeStrategy(const CheckUpgradeResponse& response) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockUpgradeEngine] Parsing UpgradeStrategy...");

    auto mapper = VersionedMapper::GetMapper("v1");
    auto strategy = mapper->parseUpgradeStrategy(response);

    if (strategy) {
        logger.info("  ✓ UpgradeStrategy parsed successfully:");
        logger.info("    - Validate Source Version: " + std::to_string(strategy->getValidateSourceVersion()));
        logger.info("    - Auto Download: " + std::to_string(strategy->getAutoDownload()));
        logger.info("    - Control High Voltage: " + std::to_string(strategy->getControlHighVoltage()));
        logger.info("    - Control Power On: " + std::to_string(strategy->getControlPowerOn()));
        logger.info("    - Enter OTA Mode: " + std::to_string(strategy->getEnterOtaMode()));
        logger.info("    - Auto Install: " + std::to_string(strategy->getAutoInstall()));
        logger.info("    - Validate Target Version: " + std::to_string(strategy->getValidateTargetVersion()));
    } else {
        logger.error("  ✗ Failed to parse UpgradeStrategy");
    }

    return strategy;
}

std::shared_ptr<DownloadPolicy> MockUpgradeEngine::parseDownloadPolicy(const CheckUpgradeResponse& response) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockUpgradeEngine] Parsing DownloadPolicy...");

    auto mapper = VersionedMapper::GetMapper("v1");
    auto policy = mapper->parseDownloadPolicy(response);

    if (policy) {
        logger.info("  ✓ DownloadPolicy parsed successfully:");
        logger.info("    - Download Network Type: " + std::to_string(policy->getDownloadNetworkType()) + 
                      " (1=WiFi, 2=any, 3=carrier)");
        logger.info("    - Timeout Seconds: " + std::to_string(policy->getDownloadTimeoutSeconds()));
        logger.info("    - ECU Download Items Count: " + std::to_string(policy->getDownloadEcuList().size()));
        
        // Print each ECU download info
        int idx = 0;
        for (const auto& ecu : policy->getDownloadEcuList()) {
            logger.debug("      ECU[" + std::to_string(idx) + "]:");
            logger.debug("        - ID: " + ecu.ecu_request_id);
            logger.debug("        - Module ID: " + ecu.ecu_sw_module_id);
            logger.debug("        - Package: " + ecu.target_package.getName());
            logger.debug("        - Size: " + std::to_string(ecu.target_package.getByteSize()) + " bytes");
            idx++;
        }
    } else {
        logger.error("  ✗ Failed to parse DownloadPolicy");
    }

    return policy;
}

std::shared_ptr<InstallPolicy> MockUpgradeEngine::parseInstallPolicy(const CheckUpgradeResponse& response) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockUpgradeEngine] Parsing InstallPolicy...");

    auto mapper = VersionedMapper::GetMapper("v1");
    auto policy = mapper->parseInstallPolicy(response);

    if (policy) {
        logger.info("  ✓ InstallPolicy parsed successfully:");
        logger.info("    - Install Retry Count: " + std::to_string(policy->getInstallRetryCount()));
        logger.info("    - Rollback Retry Count: " + std::to_string(policy->getRollbackRetryCount()));
        logger.info("    - Total Estimated Seconds: " + std::to_string(policy->getTotalEstimatedSeconds()));
        logger.info("    - ECU Group Rules Count: " + std::to_string(policy->getEcuGroupRules().size()));
        
        // Print each ECU group info
        int group_idx = 0;
        for (const auto& group : policy->getEcuGroupRules()) {
            logger.debug("      Group[" + std::to_string(group_idx) + "]:");
            logger.debug("        - Group ID: " + std::to_string(group.group_id));
            logger.debug("        - Failure Action: " + std::to_string(group.on_failure_action) + 
                          " (1=rollback, 2=stop, 3=continue)");
            logger.debug("        - ECU Members: " + std::to_string(group.group_ecus.size()));
            
            for (size_t m = 0; m < group.group_ecus.size(); m++) {
                const auto& member = group.group_ecus[m];
                logger.debug("          Member[" + std::to_string(m) + "]:");
                logger.debug("            - ECU ID: " + member.ecu_request_id);
                logger.debug("            - Priority: " + member.upgrade_priority);
                logger.debug("            - Timeout: " + std::to_string(member.upgrade_timeout_seconds) + "s");
            }
            group_idx++;
        }
    } else {
        logger.error("  ✗ Failed to parse InstallPolicy");
    }

    return policy;
}

std::shared_ptr<DisplayPolicy> MockUpgradeEngine::parseDisplayPolicy(const CheckUpgradeResponse& response) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockUpgradeEngine] Parsing DisplayPolicy...");

    auto mapper = VersionedMapper::GetMapper("v1");
    auto policy = mapper->parseDisplayPolicy(response);

    logger.info("  ✓ DisplayPolicy parsed successfully");

    return policy;
}

} // namespace ota
