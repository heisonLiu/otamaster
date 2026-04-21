// ==================== 模拟云平台网关实现 ====================
// 职责：提供CheckUpgrade、SyncInfo、Report等接口的mock实现
// 用途：Phase 1测试，避免真实网络请求
// 日志：记录请求信息、响应信息、构造过程等

#include "include/services/mock/mock_cloud_gateway.h"
#include "include/utils/logger.h"
#include <chrono>
#include <iostream>

namespace ota {

std::shared_ptr<CheckUpgradeResponse> MockCloudGateway::checkUpgrade(const CheckUpgradeRequest& request) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("================================================================================");
    logger.info("[MockCloudGateway::checkUpgrade] Simulating cloud platform upgrade check");
    logger.info("================================================================================");
    logger.info("  Request Info:");
    logger.info("    - Config Version: " + request.getConfigVersion());
    logger.info("    - Vehicle Version: " + request.getVehicleDisplayVersion());
    logger.info("    - Command ID (trigger mode): " + std::to_string(request.getCommandId()));
    logger.info("    - ECU Count: " + std::to_string(request.getEcuList().size()));

    auto response = createMockUpgradeResponse();
    
    logger.info("  Response Info:");
    logger.info("    - Response Code: " + std::to_string(response->getCode()) + " (20000=SUCCESS)");
    logger.info("    - Session ID: " + response->getSessionId());
    logger.info("    - Task ID: " + std::to_string(response->getTaskId()));
    logger.info("    - Strategy ID: " + std::to_string(response->getStrategyId()));
    logger.info("    - Baseline Version: " + response->getBaselineVersion());
    logger.info("    - Upgrade Mode: " + std::to_string(response->getUpgradeMode()));
    logger.info("  [Upgrade check completed]");
    logger.info("================================================================================");

    return response;
}

std::shared_ptr<InfoSyncResponse> MockCloudGateway::syncInfo(const InfoSyncRequest& request) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockCloudGateway::syncInfo] Simulating cloud vehicle info sync");
    logger.info("  Config Version: " + request.getConfigVersion());

    auto response = std::make_shared<InfoSyncResponse>();
    response->setCode(20000);  // SUCCESS
    response->setMsg("success");
    response->setTimestamp(std::chrono::system_clock::now().time_since_epoch().count() / 1000);

    logger.info("  [Info sync completed] Code: 20000");
    return response;
}

std::shared_ptr<ReportResponse> MockCloudGateway::report(const ReportRequest& request) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockCloudGateway::report] Reporting progress/status");
    logger.info("  Report Type: " + request.getReportType());
    logger.info("  Task ID: " + std::to_string(request.getTaskId()));

    auto response = std::make_shared<ReportResponse>();
    response->setCode(20000);  // SUCCESS
    response->setMsg("success");
    response->setTimestamp(std::chrono::system_clock::now().time_since_epoch().count() / 1000);

    logger.info("  [Report completed] Code: 20000");
    return response;
}

std::shared_ptr<CheckUpgradeResponse> MockCloudGateway::createMockUpgradeResponse() {
    auto& logger = ota::utils::Logger::getInstance();
    auto response = std::make_shared<CheckUpgradeResponse>();

    // ========== Response Header ==========
    response->setCode(20000);  // SUCCESS
    response->setMsg("success");
    response->setTimestamp(std::chrono::system_clock::now().time_since_epoch().count() / 1000);

    // ========== Response Body (data field) ==========
    logger.debug("[Mock] Constructing response data: Session/Task/Strategy...");
    response->setSessionId("SESSION_MOCK_20250101");
    response->setTaskId(1001);
    response->setStrategyId(2001);
    response->setBaselineVersion("v2.0.0");
    response->setUpgradeMode(3);  // 3=silent download and silent install

    // ========== Upgrade Strategy (UpgradeStrategy) ==========
    logger.debug("[Mock] Constructing upgrade strategy...");
    auto strategy = std::make_shared<UpgradeStrategy>();
    strategy->setValidateSourceVersion(1);   // Validate source version
    strategy->setAutoDownload(1);            // Auto download
    strategy->setControlHighVoltage(1);      // Control high voltage
    strategy->setControlPowerOn(1);          // Remote power control
    strategy->setEnterOtaMode(1);            // Enter OTA mode
    strategy->setAutoInstall(1);             // Auto install
    strategy->setValidateTargetVersion(1);   // Validate target version
    strategy->setApkSelfUpgrade(0);          // No APK self-upgrade
    response->setUpgradeStrategy(strategy);
    logger.debug("  ✓ Upgrade Strategy: autoDownload=YES, autoInstall=YES");

    // ========== Download Policy (DownloadPolicy) ==========
    logger.debug("[Mock] Constructing download policy...");
    auto download_policy = std::make_shared<DownloadPolicy>();
    download_policy->setDownloadNetworkType(2);      // Any network
    download_policy->setDownloadTimeoutSeconds(3600); // 1 hour timeout

    // Add ECU 1
    DownloadEcuItem ecu1;
    ecu1.ecu_request_id = "0x74A";
    ecu1.ecu_sw_module_id = "0xD003";
    ecu1.target_package.setName("firmware_ecu1.bin");
    ecu1.target_package.setDownloadUrl("https://ota-server/firmware/ecu1.bin");
    ecu1.target_package.setHashValue("abc123def456");
    ecu1.target_package.setByteSize(1024 * 1024);  // 1MB
    download_policy->addDownloadEcuItem(ecu1);
    
    response->setDownloadPolicy(download_policy);
    logger.debug("  ✓ Download Policy: networkType=any, timeout=3600sec, ecuCount=1");

    // ========== Install Policy (InstallPolicy) ==========
    logger.debug("[Mock] Constructing install policy...");
    auto install_policy = std::make_shared<InstallPolicy>();
    install_policy->setInstallRetryCount(3);
    install_policy->setRollbackRetryCount(1);
    install_policy->setTotalEstimatedSeconds(600);

    // Add ECU group rule
    EcuGroupRule group;
    group.group_id = 1;
    group.on_failure_action = 1;  // Rollback on failure
    group.group_rollback_retry_count = 0;

    EcuGroupMember member;
    member.ecu_request_id = "0x74A";
    member.ecu_sw_module_id = "0xD003";
    member.upgrade_priority = "0x000005";
    member.active_priority = 1;
    member.upgrade_estimated_seconds = 300;
    member.upgrade_timeout_seconds = 600;

    group.group_ecus.push_back(member);
    install_policy->addEcuGroupRule(group);

    response->setInstallPolicy(install_policy);
    logger.debug("  ✓ Install Policy: retryCount=3, rollbackRetryCount=1, totalTime=600sec");

    // ========== Display Policy (DisplayPolicy) ==========
    logger.debug("[Mock] Constructing display policy...");
    auto display_policy = std::make_shared<DisplayPolicy>();

    // Display file
    FileObject display_file;
    display_file.setName("hmi_resource.zip");
    display_file.setDownloadUrl("https://ota-server/hmi/resource.zip");
    display_file.setHashValue("xyz789abc123");
    display_file.setByteSize(512 * 1024);  // 512KB
    display_policy->getDisplayFile()->setName(display_file.getName());

    // Display info
    DisplayInfo display_info;
    display_info.vehicle_build_info.vehicle_display_version = "v2.0.0";
    display_info.vehicle_build_info.total_size = 2 * 1024 * 1024;  // 2MB

    EcuDisplayInfo ecu_display;
    ecu_display.ecu_request_id = "0x74A";
    ecu_display.ecu_sw_module_id = "0xD003";
    ecu_display.target_version = "v2.0.0";
    ecu_display.target_size = 1024 * 1024;
    display_info.ecu_list.push_back(ecu_display);

    display_policy->getDisplayInfo()->vehicle_build_info = display_info.vehicle_build_info;
    display_policy->getDisplayInfo()->ecu_list = display_info.ecu_list;

    response->setDisplayPolicy(display_policy);
    logger.debug("  ✓ Display Policy: resource=512KB, totalSize=2MB");

    logger.debug("[Mock] Response data construction completed");
    return response;
}

} // namespace ota
