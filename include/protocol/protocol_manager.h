#ifndef PROTOCOL_MANAGER_H
#define PROTOCOL_MANAGER_H

#include "include/http/http_client.h"
#include "include/dto/v1/response/check_upgrade_response.h"
#include <string>
#include <memory>

namespace ota {

// Forward declarations
class OtaContext;

// ── 认证请求/响应 ──────────────────────────────────────────────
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

// ── 检测升级请求 ───────────────────────────────────────────────
// 响应使用 dto::CheckUpgradeResponse（已包含所有策略对象）
struct CheckUpgradeRequest {
    int command_id;
    std::string config_version;
    std::string vehicle_display_version;
    std::string ecu_list;  // JSON string
    long long timestamp;
};

class ProtocolManager {
public:
    ProtocolManager();
    ~ProtocolManager();

    bool initialize(const std::string& vin);

    bool authInit(
        const AuthInitRequest& request,
        AuthInitResponse& response
    );

    bool configFetch(std::string& config_json);

    // response 使用完整 DTO（含 UpgradeStrategy / DownloadPolicy / InstallPolicy / DisplayPolicy）
    // 调用方通过 VersionedMapper 将 DTO 转换为 Domain 对象
    bool checkUpgrade(
        const CheckUpgradeRequest& request,
        CheckUpgradeResponse& response
    );

    bool verifyTask(long long task_id);

    bool report(
        const std::string& report_type,
        const std::string& report_data
    );

    std::string getDeviceId() const { return device_id_; }
    std::string getSignKey() const { return sign_key_; }
    std::string getSessionId() const { return session_id_; }

private:
    std::unique_ptr<HttpClient> http_client_;
    std::string vin_;
    std::string device_id_;
    std::string sign_key_;
    std::string session_id_;
    long long task_id_ = 0;
    long long strategy_id_ = 0;
    bool initialized_;
};

}  // namespace ota

#endif  // PROTOCOL_MANAGER_H
