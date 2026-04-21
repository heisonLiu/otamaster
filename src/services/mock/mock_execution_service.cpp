// ==================== 模拟执行服务实现 ====================
// 职责：模拟ECU刷写、回滚、激活等操作
// 用途：Phase 1测试，避免真实MCU通信
// 日志：记录刷写、回滚过程

#include "include/services/mock/mock_execution_service.h"
#include "include/utils/logger.h"
#include "include/utils/time_util.h"

namespace ota::services {

bool MockExecutionService::enterOTAMode() {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockExecutionService::enterOTAMode] Entering OTA mode");
    utils::TimeUtil::sleep(100);
    logger.info("[MockExecutionService::enterOTAMode] OTA mode activated");
    return true;
}

bool MockExecutionService::exitOTAMode() {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockExecutionService::exitOTAMode] Exiting OTA mode");
    utils::TimeUtil::sleep(100);
    logger.info("[MockExecutionService::exitOTAMode] OTA mode deactivated");
    return true;
}

bool MockExecutionService::flash(const ECUInfo& ecu, const PackageInfo& pkg, StatusCallback callback) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockExecutionService::flash] Starting ECU flash");
    logger.info("  - ECU ID: " + ecu.ecu_id);
    logger.info("  - ECU Address: 0x" + ecu.ecu_address);
    logger.info("  - Package: " + pkg.name);
    
    // 模拟刷写过程 (0-100%)
    for(int i = 0; i <= 100; i += 25) {
        utils::TimeUtil::sleep(150);
        if (callback) {
            FlashStatus status;
            status.progress = i;
            status.state = (i < 100) ? ECUState::FLASHING : ECUState::FLASH_DONE;
            callback(status);
        }
        logger.debug("  Flash progress: " + std::to_string(i) + "%");
    }
    
    logger.info("[MockExecutionService::flash] Flash complete");
    return true;
}

IExecutionService::FlashStatus MockExecutionService::getFlashStatus(const ECUInfo& ecu) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.debug("[MockExecutionService::getFlashStatus] Getting flash status for ECU: " + ecu.ecu_id);
    
    FlashStatus status;
    status.state = ECUState::FLASH_DONE;
    status.progress = 100;
    status.error_msg = "";
    return status;
}

bool MockExecutionService::rollback(const ECUInfo& ecu) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockExecutionService::rollback] Rolling back ECU");
    logger.info("  - ECU ID: " + ecu.ecu_id);
    logger.info("  - Rollback target version: " + ecu.version);
    
    utils::TimeUtil::sleep(300);
    
    logger.info("[MockExecutionService::rollback] Rollback complete");
    return true;
}

bool MockExecutionService::activate(const ECUInfo& ecu) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockExecutionService::activate] Activating new firmware on ECU");
    logger.info("  - ECU ID: " + ecu.ecu_id);
    
    utils::TimeUtil::sleep(100);
    
    logger.info("[MockExecutionService::activate] Activation complete");
    return true;
}

bool MockExecutionService::readECUInfo(ECUInfo& ecu) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.debug("[MockExecutionService::readECUInfo] Reading ECU info");
    
    ecu.version = "v2.0.0";
    ecu.state = ECUState::IDLE;
    
    logger.debug("  - ECU Version: " + ecu.version);
    return true;
}

} // namespace ota::services
