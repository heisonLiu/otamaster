#pragma once

#include <string>
#include <vector>
#include <map>
#include <cstdint>

namespace ota::dto {

// ==================== 通用字段 ====================

// 扩展字段
struct ExtensionField {
    std::string key;
    std::string value;
};

// 文件对象（来自协议3.2.3.2）
struct FileObject {
    std::string name;
    std::string download_url;
    std::string hash_value;             // SHA256
    uint64_t byte_size;
    int assembly_mode;                  // 0=ZIP, 1=无压缩, 2=流式拼接
};

// ==================== 请求DTO ====================

// 车辆初始化请求（/auth/init）
struct AuthRequest {
    std::string vin;                    // 车辆识别号
    int diag_channel_type;              // 诊断通道：1=CAN, 2=ETH
    long timestamp;                     // 请求时间戳
    std::vector<ExtensionField> extensions;
    
    AuthRequest() : diag_channel_type(1), timestamp(0) {}
};

// 获取配置请求（/config/fetch）
struct ConfigRequest {
    long timestamp;
    std::vector<ExtensionField> extensions;
    
    ConfigRequest() : timestamp(0) {}
};

// 同步车辆信息请求（/info/sync）
struct SyncRequest {
    long timestamp;
    std::string baseline_version;
    std::string vehicle_display_version;
    std::string config_version;
    
    // ECU列表项
    struct ECUListItem {
        std::string ecu_request_id;
        std::string ecu_sw_module_id;
        std::vector<std::pair<std::string, std::string>> resources;  // key-value资源
        std::string composite_key;
        std::string composite_value;
        std::string error_code;
    };
    
    std::vector<ECUListItem> ecu_list;
    
    struct ModuleVersion {
        std::string module_name;
        std::string module_version;
    };
    std::vector<ModuleVersion> module_versions;
    
    struct NetworkStatus {
        std::string access_type;        // "2G", "3G", "4G", "5G", "WiFi", "Other"
    };
    NetworkStatus network_status;
    
    std::vector<ExtensionField> extensions;
    
    SyncRequest() : timestamp(0) {}
};

// 检测升级请求（/upgrade/check）
struct CheckUpgradeRequest {
    int command_id;                     // 1=用户触发, 2=系统启动, 3=消息推送, 4=移动端
    long timestamp;
    std::string baseline_version;
    std::string vehicle_display_version;
    std::string config_version;
    long task_id;                       // 推送检测场景必填
    
    struct ECUListItem {
        std::string ecu_request_id;
        std::string ecu_sw_module_id;
        std::vector<std::pair<std::string, std::string>> resources;
        std::string composite_key;
        std::string composite_value;
        std::string error_code;
    };
    
    std::vector<ECUListItem> ecu_list;
    
    struct ModuleVersion {
        std::string module_name;
        std::string module_version;
    };
    std::vector<ModuleVersion> module_versions;
    
    struct NetworkStatus {
        std::string access_type;
    };
    NetworkStatus network_status;
    
    std::vector<ExtensionField> extensions;
    
    CheckUpgradeRequest() : command_id(1), timestamp(0), task_id(-1) {}
};

// 状态上报请求（/common/report）
struct ReportRequest {
    long timestamp;
    std::string session_id;
    long task_id;
    long strategy_id;
    long sequence_id;
    std::string report_type;            // VEHICLE_STATE/ECU_STATE/PROGRESS/EVENT
    std::string report_data;            // JSON字符串
    std::vector<ExtensionField> extensions;
    
    ReportRequest() : timestamp(0), task_id(-1), strategy_id(-1), sequence_id(0) {}
};

// 任务验证请求（/task/verify）
struct TaskVerifyRequest {
    long timestamp;
    long task_id;
    long strategy_id;
    std::vector<ExtensionField> extensions;
    
    TaskVerifyRequest() : timestamp(0), task_id(-1), strategy_id(-1) {}
};

// 获取上传URL请求（/file/upload-url）
struct UploadUrlRequest {
    long timestamp;
    std::vector<ExtensionField> extensions;
    
    UploadUrlRequest() : timestamp(0) {}
};

// ==================== 响应DTO ====================

// 通用响应头
struct BaseResponse {
    int code;                           // 状态码
    std::string msg;                    // 状态说明
    long timestamp;                     // 响应时间戳(秒)
    
    BaseResponse() : code(0), timestamp(0) {}
};

// 车辆初始化响应（/auth/init）
struct AuthResponse : public BaseResponse {
    struct Data {
        std::string device_id;
        std::string sign_key;
        std::string model_code;
        
        struct ICPInfo {
            std::string language;
            std::string name;
            std::string url;
        };
        std::vector<ICPInfo> icp_info;
    };
    Data data;
};

// 获取配置响应（/config/fetch）
struct ConfigResponse : public BaseResponse {
    struct Data {
        std::string config_version;
        FileObject config_file;
    };
    Data data;
};

// 同步车辆信息响应（/info/sync）
struct SyncResponse : public BaseResponse {
    // code 20000: 成功，配置最新
    // code 20002: 成功，配置需要更新
    std::string baseline_version;       // 可选
};

// 检测升级响应（/upgrade/check）
struct CheckUpgradeResponse : public BaseResponse {
    struct Data {
        std::string session_id;
        long task_id;
        long strategy_id;
        std::string baseline_version;
        int upgrade_mode;
        
        struct UpgradeStrategy {
            int validate_source_version;
            int auto_download;
            int control_high_voltage;
            int control_power_on;
            int enter_ota_mode;
            int auto_install;
            int validate_target_version;
            int apk_self_upgrade;
        };
        UpgradeStrategy upgrade_strategy;
        
        // DisplayPolicy、DownloadPolicy、InstallPolicy等完整内容
        // 在实际实现中需要补充，这里为简化版本
    };
    Data data;
};

// 状态上报响应（/common/report）
struct ReportResponse : public BaseResponse {
    // 空body，仅返回code和msg
};

// 任务验证响应（/task/verify）
struct TaskVerifyResponse : public BaseResponse {
    // 空body，仅返回code和msg
};

// 获取上传URL响应（/file/upload-url）
struct UploadUrlResponse : public BaseResponse {
    struct Data {
        std::string upload_url;
        std::string file_path;
    };
    Data data;
};

} // namespace ota::dto
