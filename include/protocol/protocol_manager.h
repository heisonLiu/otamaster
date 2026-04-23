#ifndef PROTOCOL_MANAGER_H
#define PROTOCOL_MANAGER_H

#include "include/http/http_client.h"
#include "include/models/download_policy.h"
#include "include/models/install_policy.h"
#include "include/models/display_policy.h"
#include "include/models/upgrade_strategy.h"
#include <string>
#include <map>
#include <memory>

namespace ota {

// Forward declarations
class OtaContext;

// Request/Response data structures
struct AuthInitRequest {
    std::string vin;
    int diag_channel_type;
    long long timestamp;
};

struct AuthInitResponse {
    int code;
    std::string device_id;
    std::string sign_key;
    std::string model_code;
};

struct CheckUpgradeRequest {
    int command_id;
    std::string config_version;
    std::string vehicle_display_version;
    std::string ecu_list;  // JSON string
    long long timestamp;
};

struct CheckUpgradeResponse {
    int code;
    std::string session_id;
    long long task_id;
    long long strategy_id;
    int upgrade_mode = 0;            // 升级模式：1=普通, 2=静默下载/普通安装, 3=全静默
    std::string baseline_version;    // 当前基线版本（用于上报）
};

class ProtocolManager {
public:
    ProtocolManager();
    ~ProtocolManager();

    /**
     * Initialize protocol manager
     * @param vin: Vehicle VIN
     * @return true if successful
     */
    bool initialize(const std::string& vin);

    /**
     * Call auth/init to get deviceId and signKey
     * @param request: Auth init request
     * @param response: Output response
     * @return true if successful
     */
    bool authInit(
        const AuthInitRequest& request,
        AuthInitResponse& response
    );

    /**
     * Call config/fetch to get configuration
     * @param config_json: Output config JSON
     * @return true if successful
     */
    bool configFetch(std::string& config_json);

    /**
     * Call upgrade/check to get upgrade strategy
     * @param request: Check upgrade request
     * @param response: Output response
     * @return true if successful
     */
    bool checkUpgrade(
        const CheckUpgradeRequest& request,
        CheckUpgradeResponse& response
    );

    /**
     * Call task/verify to verify task validity
     * @param task_id: Task ID to verify
     * @return true if task is valid
     */
    bool verifyTask(long long task_id);

    /**
     * Call common/report to report state/progress
     * @param report_type: Report type (VEHICLE_STATE_REPORT, etc.)
     * @param report_data: Report data JSON
     * @return true if successful
     */
    bool report(
        const std::string& report_type,
        const std::string& report_data
    );

    // Getters
    std::string getDeviceId() const { return device_id_; }
    std::string getSignKey() const { return sign_key_; }
    std::string getSessionId() const { return session_id_; }
    
    std::shared_ptr<DownloadPolicy> getDownloadPolicy() const { return download_policy_; }
    std::shared_ptr<InstallPolicy> getInstallPolicy() const { return install_policy_; }
    std::shared_ptr<DisplayPolicy> getDisplayPolicy() const { return display_policy_; }
    std::shared_ptr<UpgradeStrategy> getUpgradeStrategy() const { return upgrade_strategy_; }

private:
    std::unique_ptr<HttpClient> http_client_;
    std::string vin_;
    std::string device_id_;
    std::string sign_key_;
    std::string session_id_;
    long long task_id_ = 0;
    long long strategy_id_ = 0;
    bool initialized_;
    
    // Policy objects constructed from HTTP response
    std::shared_ptr<DownloadPolicy> download_policy_;
    std::shared_ptr<InstallPolicy> install_policy_;
    std::shared_ptr<DisplayPolicy> display_policy_;
    std::shared_ptr<UpgradeStrategy> upgrade_strategy_;
};

}  // namespace ota

#endif  // PROTOCOL_MANAGER_H
