#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace ota {

// ECU软件版本信息
struct EcuSwModule {
    std::string ecu_sw_module_id;   // 软件模块ID，如 "0xD003"
    std::string current_version;    // 当前版本，如 "v1.0.0"
};

// ECU信息（信息同步用）
struct EcuSyncInfo {
    std::string ecu_request_id;     // ECU请求ID，如 "0x74A"
    std::string ecu_hw_version;     // 硬件版本
    std::vector<EcuSwModule> sw_modules;  // 软件模块列表
};

// 网络状态
struct NetworkSyncStatus {
    int network_type = 0;           // 0=无网络, 1=WiFi, 2=4G/5G
    std::string network_name;       // 网络名称（WiFi SSID）
    int signal_strength = 0;        // 信号强度 0-100
};

// 信息同步请求 DTO
class InfoSyncRequest {
public:
    InfoSyncRequest() = default;
    ~InfoSyncRequest() = default;

    int64_t getTimestamp() const { return timestamp_; }
    void setTimestamp(int64_t ts) { timestamp_ = ts; }

    std::string getBaselineVersion() const { return baseline_version_; }
    void setBaselineVersion(const std::string& v) { baseline_version_ = v; }

    std::string getVehicleDisplayVersion() const { return vehicle_display_version_; }
    void setVehicleDisplayVersion(const std::string& v) { vehicle_display_version_ = v; }

    std::string getConfigVersion() const { return config_version_; }
    void setConfigVersion(const std::string& v) { config_version_ = v; }

    // ECU 列表
    const std::vector<EcuSyncInfo>& getEcuList() const { return ecu_list_; }
    void addEcuInfo(const EcuSyncInfo& info) { ecu_list_.push_back(info); }
    void setEcuList(const std::vector<EcuSyncInfo>& list) { ecu_list_ = list; }

    // 网络状态
    const NetworkSyncStatus& getNetworkStatus() const { return network_status_; }
    void setNetworkStatus(const NetworkSyncStatus& status) { network_status_ = status; }

private:
    int64_t timestamp_ = 0;
    std::string baseline_version_;
    std::string vehicle_display_version_;
    std::string config_version_;
    std::vector<EcuSyncInfo> ecu_list_;
    NetworkSyncStatus network_status_;
};

} // namespace ota
