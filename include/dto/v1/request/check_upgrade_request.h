#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace ota {

// ECU资源项
struct EcuResource {
    std::string key;
    std::string value;
};

// ECU信息
struct EcuInfo {
    std::string ecu_request_id;      // ECU诊断请求ID
    std::string ecu_sw_module_id;    // ECU软件模块ID
    std::vector<EcuResource> resources;  // ECU资源列表
    std::string composite_key;       // 组合key
    std::string composite_value;     // 组合value
};

// 网络状态
struct NetworkStatus {
    std::string access_type;  // 2G/3G/4G/5G/WiFi/Other
};

// 模块版本信息
struct ModuleVersion {
    std::string module_name;
    std::string module_version;
};

// 检测升级请求 DTO
class CheckUpgradeRequest {
public:
    CheckUpgradeRequest() = default;
    ~CheckUpgradeRequest() = default;

    // 触发方式：1=用户, 2=系统启动, 3=消息推送, 4=移动端
    int getCommandId() const { return command_id_; }
    void setCommandId(int id) { command_id_ = id; }

    // 请求时间戳（秒）
    int64_t getTimestamp() const { return timestamp_; }
    void setTimestamp(int64_t ts) { timestamp_ = ts; }

    // 基线版本号
    std::string getBaselineVersion() const { return baseline_version_; }
    void setBaselineVersion(const std::string& v) { baseline_version_ = v; }

    // 车辆显示版本号
    std::string getVehicleDisplayVersion() const { return vehicle_display_version_; }
    void setVehicleDisplayVersion(const std::string& v) { vehicle_display_version_ = v; }

    // 配置版本号
    std::string getConfigVersion() const { return config_version_; }
    void setConfigVersion(const std::string& v) { config_version_ = v; }

    // 任务ID
    int64_t getTaskId() const { return task_id_; }
    void setTaskId(int64_t id) { task_id_ = id; }

    // ECU列表
    const std::vector<EcuInfo>& getEcuList() const { return ecu_list_; }
    void addEcuInfo(const EcuInfo& ecu) { ecu_list_.push_back(ecu); }
    void setEcuList(const std::vector<EcuInfo>& list) { ecu_list_ = list; }

    // 模块版本列表
    const std::vector<ModuleVersion>& getModuleVersions() const { return module_versions_; }
    void addModuleVersion(const ModuleVersion& mv) { module_versions_.push_back(mv); }

    // 网络状态
    NetworkStatus* getNetworkStatus() { return &network_status_; }
    void setNetworkStatus(const NetworkStatus& ns) { network_status_ = ns; }

private:
    int command_id_ = 1;
    int64_t timestamp_ = 0;
    std::string baseline_version_;
    std::string vehicle_display_version_;
    std::string config_version_;
    int64_t task_id_ = -1;
    std::vector<EcuInfo> ecu_list_;
    std::vector<ModuleVersion> module_versions_;
    NetworkStatus network_status_;
};

} // namespace ota
