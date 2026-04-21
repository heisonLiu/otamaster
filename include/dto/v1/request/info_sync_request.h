#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace ota {

// 信息同步请求 DTO（简化版）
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

    // ECU列表、模块版本列表、网络状态等先省略

private:
    int64_t timestamp_ = 0;
    std::string baseline_version_;
    std::string vehicle_display_version_;
    std::string config_version_;
};

} // namespace ota
