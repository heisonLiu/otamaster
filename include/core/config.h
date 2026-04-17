#ifndef OTA_CORE_CONFIG_H
#define OTA_CORE_CONFIG_H

// 配置说明：
// 这些是OTA系统的所有可配置参数，由云端系统下发。
// 默认值仅用于本地开发测试，实际运行时会被云端JSON覆盖。
// Step 2的JSON模块负责解析云端配置并更新这些值。

namespace ota {

// ==================== 预检查配置（云端可配） ====================
struct PreCheckConfig {
    // 最低电池百分比 (云端下发: 范围 10-50)
    int min_battery_percent = 20;
    
    // 最高允许车速 km/h (云端下发: 范围 0-10)
    int max_vehicle_speed = 5;
    
    // 是否要求车辆停止 (云端下发: 一般为true)
    bool require_vehicle_stopped = true;
    
    // 要求的档位 (云端下发: 一般为'P')
    char required_gear = 'P';
    
    // 检查超时时间毫秒 (云端下发: 范围 3000-10000)
    int check_timeout_ms = 5000;
};

// ==================== 下载配置（云端可配） ====================
struct DownloadConfig {
    // 下载超时时间毫秒 (云端下发: 范围 60000-600000)
    int timeout_ms = 300000;
    
    // 重试次数 (云端下发: 范围 1-5)
    int retry_count = 3;
    
    // 单个分块大小字节 (云端下发: 范围 512KB-10MB)
    int chunk_size = 1024 * 1024;
    
    // 是否启用断点续传 (云端下发: 根据网络状况)
    bool enable_resume = true;
};

// ==================== 验证配置（云端可配） ====================
struct VerificationConfig {
    // 是否检查固件签名 (云端下发: 根据安全等级)
    bool check_signature = true;
    
    // 是否检查固件哈希 (云端下发: 根据安全等级)
    bool check_hash = true;
    
    // 验证超时时间毫秒 (云端下发: 范围 10000-60000)
    int timeout_ms = 30000;
};

// ==================== 安装配置（云端可配） ====================
struct InstallationConfig {
    // 安装超时时间毫秒 (云端下发: 根据固件大小，通常 300000-900000)
    int timeout_ms = 600000;
    
    // 是否启用出错回滚 (云端下发: 根据OTA策略)
    bool enable_rollback = true;
    
    // 最大重试次数 (云端下发: 范围 1-5)
    int max_retry_count = 2;
};

// ==================== 全局配置管理 ====================
struct OtaConfig {
    PreCheckConfig precheck;
    DownloadConfig download;
    VerificationConfig verification;
    InstallationConfig installation;
    
    // 获取全局单例实例
    static OtaConfig& getInstance() {
        static OtaConfig instance;
        return instance;
    }
    
    // 用于Step 2: 从云端JSON数据初始化配置
    // 实现在Step 2的JSON模块中
    // void loadFromJson(const json& cloud_config);
};

} // namespace ota

#endif // OTA_CORE_CONFIG_H
