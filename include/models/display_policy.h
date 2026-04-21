#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include "file_object.h"

namespace ota {

// ECU显示信息
struct EcuDisplayInfo {
    std::string ecu_request_id;
    std::string ecu_sw_module_id;
    std::string target_version;  // 目标版本号
    int64_t target_size = 0;     // 目标包大小（字节）
};

// 车辆版本信息
struct VehicleBuildInfo {
    std::string vehicle_display_version;  // 显示版本号
    int64_t total_size = 0;               // 总包大小（字节）
};

// 显示信息
struct DisplayInfo {
    VehicleBuildInfo vehicle_build_info;
    std::vector<EcuDisplayInfo> ecu_list;
};

// 显示策略
class DisplayPolicy {
public:
    DisplayPolicy() = default;
    ~DisplayPolicy() = default;

    FileObject* getDisplayFile() { return &display_file_; }
    void setDisplayFile(const FileObject& file) { display_file_ = file; }

    DisplayInfo* getDisplayInfo() { return &display_info_; }
    void setDisplayInfo(const DisplayInfo& info) { display_info_ = info; }

private:
    FileObject display_file_;       // 界面资源文件
    DisplayInfo display_info_;      // 界面信息
};

} // namespace ota
