#ifndef OTA_DATA_STRUCTURES_INSTALL_POLICY_H
#define OTA_DATA_STRUCTURES_INSTALL_POLICY_H

#include <string>
#include <vector>
#include <cstdint>
#include "../common/types.h"

namespace ota {

// ==================== 升级安装策略定义 ====================

class InstallPolicy {
public:
    // 前置条件检查
    bool check_battery;              // 是否检查电量（推荐 >= 50%）
    uint8_t min_battery_percent;     // 最小电量百分比
    
    bool check_vehicle_speed;        // 是否检查车速（推荐停车）
    uint16_t max_vehicle_speed;      // 最大允许车速（km/h）
    
    bool check_gear;                 // 是否检查档位（推荐P档或N档）
    
    bool check_temperature;          // 是否检查温度
    int16_t min_temperature;         // 最小温度（摄氏度）
    int16_t max_temperature;         // 最大温度（摄氏度）
    
    // ECU升级顺序（依赖关系）
    std::vector<std::string> ecu_sequence;  // ECU执行顺序
    bool allow_parallel;                    // 是否允许并行升级
    
    // 升级策略参数
    uint32_t max_retry_count;               // 最大重试次数
    uint32_t retry_interval_seconds;        // 重试间隔（秒）
    
    UpgradeStrategy upgrade_strategy;       // 升级策略
    uint32_t scheduled_time_unix;           // 预约时间（UNIX时间戳，仅SCHEDULED策略使用）
    
    // 回滚策略
    bool support_rollback;                  // 是否支持回滚
    bool auto_rollback_on_fail;            // 失败时自动回滚
    
    // 构造函数
    InstallPolicy() 
        : check_battery(true), min_battery_percent(50),
          check_vehicle_speed(true), max_vehicle_speed(5),
          check_gear(true),
          check_temperature(true), min_temperature(-20), max_temperature(60),
          allow_parallel(false),
          max_retry_count(3), retry_interval_seconds(30),
          upgrade_strategy(UpgradeStrategy::SILENT),
          scheduled_time_unix(0),
          support_rollback(true), auto_rollback_on_fail(true) {}
    
    // 获取策略信息
    std::string toString() const;
};

} // namespace ota

#endif // OTA_DATA_STRUCTURES_INSTALL_POLICY_H
