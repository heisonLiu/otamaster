#include "include/protocol/protocol_manager.h"
#include <sstream>
#include <iostream>

namespace ota {

ProtocolManager::ProtocolManager()
    : http_client_(std::make_unique<HttpClient>()),
      initialized_(false) {}

ProtocolManager::~ProtocolManager() = default;

bool ProtocolManager::initialize(const std::string& vin) {
    vin_ = vin;
    
    // Initialize HTTP client
    std::string base_url = "https://api.example.com";  // Placeholder
    if (!http_client_->initialize(base_url)) {
        std::cout << "[PROTOCOL] ERROR: Failed to init HTTP client" << std::endl;
        return false;
    }

    // Call auth/init
    AuthInitRequest auth_req;
    auth_req.vin = vin;
    auth_req.diag_channel_type = 1;
    auth_req.timestamp = 1705824000;

    AuthInitResponse auth_resp;
    if (!authInit(auth_req, auth_resp)) {
        std::cout << "[PROTOCOL] ERROR: auth/init failed" << std::endl;
        return false;
    }

    if (auth_resp.code != 20000) {
        std::cout << "[PROTOCOL] ERROR: auth/init returned code " << auth_resp.code << std::endl;
        return false;
    }

    device_id_ = auth_resp.device_id;
    sign_key_ = auth_resp.sign_key;
    initialized_ = true;

    std::cout << "[PROTOCOL] Initialized successfully" << std::endl;

    return true;
}

bool ProtocolManager::authInit(
    const AuthInitRequest& request,
    AuthInitResponse& response) {
    
    std::cout << "[PROTOCOL] Calling auth/init" << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"vin\":\"" << request.vin << "\","
        << "\"diagChannelType\":" << request.diag_channel_type << ","
        << "\"timestamp\":" << request.timestamp
        << "}";
    
    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post("/vehicle-api/v2/auth/init", request_json, http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    // Parse mock response
    response.code = http_resp.code;
    
    // Mock parsing: Extract from response body
    // In production, use JSON parser library
    if (response.code == 20000) {
        response.device_id = "e0984588053b2873a1d19f3e2b8c7d9e";
        response.sign_key = "0d5fdcf89147040a5c8b3f2e9a1d4c6e7b8f3a2c5d9e1f4a7b8c9d0e1f2a3b";
        response.model_code = "T1X_2024";
    }

    return true;
}

bool ProtocolManager::configFetch(std::string& config_json) {
    std::cout << "[PROTOCOL] Calling config/fetch" << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"timestamp\":1705824000"
        << "}";

    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post(
        std::string("/vehicle-api/v2/") + device_id_ + "/config/fetch",
        request_json,
        http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    if (http_resp.code != 20000) {
        std::cout << "[PROTOCOL] ERROR: config/fetch failed with code " << http_resp.code << std::endl;
        return false;
    }

    config_json = http_resp.body;
    return true;
}

bool ProtocolManager::checkUpgrade(
    const CheckUpgradeRequest& request,
    CheckUpgradeResponse& response) {
    
    std::cout << "[PROTOCOL] Calling upgrade/check" << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"commandId\":" << request.command_id << ","
        << "\"configVersion\":\"" << request.config_version << "\","
        << "\"vehicleDisplayVersion\":\"" << request.vehicle_display_version << "\","
        << "\"ecuList\":" << request.ecu_list << ","
        << "\"timestamp\":" << request.timestamp
        << "}";

    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post(
        std::string("/vehicle-api/v2/") + device_id_ + "/upgrade/check",
        request_json,
        http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    response.code = http_resp.code;
    
    if (response.code == 20000 || response.code == 20001) {
        // Mock parsing
        response.session_id = "1774509851253VMX0rAWS";
        response.task_id = 2009109195678208000;
        response.strategy_id = 2037047882768961500;
        response.upgrade_mode = 1;           // 普通升级模式
        response.baseline_version = "V1.0.0";  // 当前基线版本
        session_id_ = response.session_id;
        task_id_ = response.task_id;
        strategy_id_ = response.strategy_id;
        
        // ========== 构造 Policy 对象 ==========
        
        // Download Policy
        download_policy_ = std::make_shared<DownloadPolicy>();
        download_policy_->setDownloadNetworkType(2);      // Any network
        download_policy_->setDownloadTimeoutSeconds(3600); // 1 hour timeout
        
        DownloadEcuItem ecu1;
        ecu1.ecu_request_id = "0x74A";
        ecu1.ecu_sw_module_id = "0xD003";
        ecu1.dst_pkg.pkg_type = 1;                          // 整包
        ecu1.dst_pkg.target_version = "v2.0.0";
        ecu1.dst_pkg.pkg_file.setName("firmware_ecu1.bin");
        ecu1.dst_pkg.pkg_file.setDownloadUrl("https://ota-server/firmware/ecu1.bin");
        ecu1.dst_pkg.pkg_file.setHashValue("abc123def456");
        ecu1.dst_pkg.pkg_file.setByteSize(1024 * 1024);    // 1MB        download_policy_->addDownloadEcuItem(ecu1);
        
        // Install Policy
        install_policy_ = std::make_shared<InstallPolicy>();
        install_policy_->setInstallRetryCount(3);
        install_policy_->setRollbackRetryCount(1);
        install_policy_->setTotalEstimatedSeconds(600);
        // 静默安装时间窗口（mock: 0=不限制）
        install_policy_->setAutoInstallStartTime(0);
        install_policy_->setAutoInstallEndTime(0);
        install_policy_->setRecommendInstallTime(0);
        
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
        install_policy_->addEcuGroupRule(group);
        
        // Display Policy
        display_policy_ = std::make_shared<DisplayPolicy>();
        
        FileObject display_file;
        display_file.setName("hmi_resource.zip");
        display_file.setDownloadUrl("https://ota-server/hmi/resource.zip");
        display_file.setHashValue("xyz789abc123");
        display_file.setByteSize(512 * 1024);  // 512KB
        display_policy_->getDisplayFile()->setName(display_file.getName());
        
        DisplayInfo display_info;
        display_info.vehicle_build_info.vehicle_display_version = "v2.0.0";
        display_info.vehicle_build_info.total_size = 2 * 1024 * 1024;  // 2MB
        
        EcuDisplayInfo ecu_display;
        ecu_display.ecu_request_id = "0x74A";
        ecu_display.ecu_sw_module_id = "0xD003";
        ecu_display.target_version = "v2.0.0";
        ecu_display.target_size = 1024 * 1024;
        display_info.ecu_list.push_back(ecu_display);
        
        display_policy_->getDisplayInfo()->vehicle_build_info = display_info.vehicle_build_info;
        display_policy_->getDisplayInfo()->ecu_list = display_info.ecu_list;
        
        // Upgrade Strategy
        upgrade_strategy_ = std::make_shared<UpgradeStrategy>();
        upgrade_strategy_->setValidateSourceVersion(1);
        upgrade_strategy_->setAutoDownload(1);
        upgrade_strategy_->setControlHighVoltage(1);
        upgrade_strategy_->setControlPowerOn(1);
        upgrade_strategy_->setEnterOtaMode(1);
        upgrade_strategy_->setAutoInstall(1);
        upgrade_strategy_->setValidateTargetVersion(1);
        upgrade_strategy_->setApkSelfUpgrade(0);
        
        std::cout << "[PROTOCOL] Policy objects constructed successfully" << std::endl;
    }

    return true;
}

bool ProtocolManager::verifyTask(long long task_id) {
    std::cout << "[PROTOCOL] Calling task/verify for task " << task_id << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"taskId\":" << task_id << ","
        << "\"timestamp\":1705824000"
        << "}";

    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post(
        std::string("/vehicle-api/v2/") + device_id_ + "/task/verify",
        request_json,
        http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    if (http_resp.code != 20000) {
        std::cout << "[PROTOCOL] ERROR: task/verify failed with code " << http_resp.code << std::endl;
        return false;
    }

    return true;
}

bool ProtocolManager::report(
    const std::string& report_type,
    const std::string& report_data) {
    
    std::cout << "[PROTOCOL] Calling common/report, type: " << report_type << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"sessionId\":\"" << session_id_ << "\","
        << "\"taskId\":" << task_id_ << ","
        << "\"strategyId\":" << strategy_id_ << ","
        << "\"timestamp\":1705824100,"
        << "\"reportType\":\"" << report_type << "\","
        << "\"reportData\":" << report_data
        << "}";

    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post(
        std::string("/vehicle-api/v2/") + device_id_ + "/common/report",
        request_json,
        http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    if (http_resp.code != 20000) {
        std::cout << "[PROTOCOL] ERROR: common/report failed with code " << http_resp.code << std::endl;
        return false;
    }

    return true;
}

}  // namespace ota
