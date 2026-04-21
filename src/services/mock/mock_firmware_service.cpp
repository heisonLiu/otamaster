// ==================== 模拟固件服务实现 ====================
// 职责：模拟固件下载、验证、解密等操作
// 用途：Phase 1测试，避免真实文件操作
// 日志：记录下载、验证过程

#include "include/services/mock/mock_firmware_service.h"
#include "include/utils/logger.h"
#include "include/utils/time_util.h"

namespace ota::services {

bool MockFirmwareService::download(const PackageInfo& pkg, ProgressCallback callback) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockFirmwareService::download] Starting firmware download");
    logger.info("  - Package Name: " + pkg.name);
    logger.info("  - Package Size: " + std::to_string(pkg.byte_size) + " bytes");
    logger.info("  - Download URL: " + pkg.download_url);
    
    // 模拟下载过程 (0-100%)
    for(int i = 0; i <= 100; i += 20) {
        utils::TimeUtil::sleep(100);
        if (callback) callback(i);
        logger.debug("  Download progress: " + std::to_string(i) + "%");
    }
    
    logger.info("[MockFirmwareService::download] Download complete");
    return true;
}

bool MockFirmwareService::verify(const PackageInfo& pkg) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockFirmwareService::verify] Verifying firmware integrity");
    logger.info("  - Package: " + pkg.name);
    logger.info("  - Expected Hash: " + pkg.file_hash);
    logger.debug("  - Computing hash...");
    
    utils::TimeUtil::sleep(200);
    
    logger.debug("  - Computed Hash: " + pkg.file_hash);
    logger.info("[MockFirmwareService::verify] Verification passed");
    return true;
}

bool MockFirmwareService::decrypt(const PackageInfo& pkg) {
    auto& logger = ota::utils::Logger::getInstance();
    
    if (!pkg.encrypted_flag) {
        logger.debug("[MockFirmwareService::decrypt] Package is not encrypted, skipping");
        return true;
    }
    
    logger.info("[MockFirmwareService::decrypt] Decrypting firmware");
    logger.info("  - Encryption Algorithm: AES-256");
    logger.info("  - Key ID: 0x" + pkg.key_id);
    
    utils::TimeUtil::sleep(200);
    
    logger.info("[MockFirmwareService::decrypt] Decryption successful");
    return true;
}

bool MockFirmwareService::unpack(const PackageInfo& pkg) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockFirmwareService::unpack] Unpacking firmware");
    logger.info("  - Package: " + pkg.name);
    
    utils::TimeUtil::sleep(100);
    
    logger.info("[MockFirmwareService::unpack] Unpacking complete");
    return true;
}

} // namespace ota::services
