// ==================== V1协议Mapper实现 ====================
// 职责：将CheckUpgradeResponse (DTO层) 转换为业务模型
// 原则：DTO是网络协议格式，Models是业务逻辑格式，Mapper负责转换
// 日志：记录每个策略的解析过程和关键参数

#include "include/dto/mapper/v1_mapper.h"
#include "include/dto/v1/response/check_upgrade_response.h"
#include "include/models/upgrade_strategy.h"
#include "include/models/download_policy.h"
#include "include/models/install_policy.h"
#include "include/models/display_policy.h"
#include "include/utils/logger.h"

namespace ota {

// [V1Mapper] 解析升级策略
std::shared_ptr<UpgradeStrategy> V1Mapper::parseUpgradeStrategy(const CheckUpgradeResponse& response) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.debug("[V1Mapper::parseUpgradeStrategy] Parsing upgrade strategy...");

    auto strategy = response.getUpgradeStrategy();
    if (!strategy) {
        logger.warn("[V1Mapper::parseUpgradeStrategy] UpgradeStrategy is null, using default");
        strategy = new UpgradeStrategy();
    }

    auto result = std::make_shared<UpgradeStrategy>(*strategy);
    logger.info("[V1Mapper::parseUpgradeStrategy] Strategy parsed successfully");
    logger.debug("  validateSourceVersion=" + std::to_string(result->getValidateSourceVersion()) +
                   ", autoDownload=" + std::to_string(result->getAutoDownload()) +
                   ", autoInstall=" + std::to_string(result->getAutoInstall()));
    return result;
}

// [V1Mapper] 解析下载策略
std::shared_ptr<DownloadPolicy> V1Mapper::parseDownloadPolicy(const CheckUpgradeResponse& response) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.debug("[V1Mapper::parseDownloadPolicy] Parsing download policy...");

    auto policy = response.getDownloadPolicy();
    if (!policy) {
        logger.warn("[V1Mapper::parseDownloadPolicy] DownloadPolicy is null, using default");
        policy = new DownloadPolicy();
    }

    auto result = std::make_shared<DownloadPolicy>(*policy);
    logger.info("[V1Mapper::parseDownloadPolicy] Policy parsed successfully");
    logger.debug("  networkType=" + std::to_string(result->getDownloadNetworkType()) +
                   ", timeoutSec=" + std::to_string(result->getDownloadTimeoutSeconds()) +
                   ", ecuCount=" + std::to_string(result->getDownloadEcuList().size()));
    return result;
}

// [V1Mapper] 解析安装策略
std::shared_ptr<InstallPolicy> V1Mapper::parseInstallPolicy(const CheckUpgradeResponse& response) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.debug("[V1Mapper::parseInstallPolicy] Parsing install policy...");

    auto policy = response.getInstallPolicy();
    if (!policy) {
        logger.warn("[V1Mapper::parseInstallPolicy] InstallPolicy is null, using default");
        policy = new InstallPolicy();
    }

    auto result = std::make_shared<InstallPolicy>(*policy);
    logger.info("[V1Mapper::parseInstallPolicy] Policy parsed successfully");
    logger.debug("  installRetry=" + std::to_string(result->getInstallRetryCount()) +
                   ", rollbackRetry=" + std::to_string(result->getRollbackRetryCount()) +
                   ", ecuGroupCount=" + std::to_string(result->getEcuGroupRules().size()));
    return result;
}

// [V1Mapper] 解析显示策略
std::shared_ptr<DisplayPolicy> V1Mapper::parseDisplayPolicy(const CheckUpgradeResponse& response) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.debug("[V1Mapper::parseDisplayPolicy] Parsing display policy...");

    auto policy = response.getDisplayPolicy();
    if (!policy) {
        logger.warn("[V1Mapper::parseDisplayPolicy] DisplayPolicy is null, using default");
        policy = new DisplayPolicy();
    }

    auto result = std::make_shared<DisplayPolicy>(*policy);
    logger.info("[V1Mapper::parseDisplayPolicy] Policy parsed successfully");
    return result;
}

} // namespace ota
