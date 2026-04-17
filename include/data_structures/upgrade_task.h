#ifndef OTA_DATA_STRUCTURES_UPGRADE_TASK_H
#define OTA_DATA_STRUCTURES_UPGRADE_TASK_H

#include <string>
#include <vector>
#include <cstdint>
#include <map>
#include "../common/types.h"
#include "download_task.h"
#include "install_policy.h"

namespace ota {

// ==================== 升级任务定义 ====================

class UpgradeTask {
public:
    // 基本信息
    std::string task_id;                    // 升级任务ID
    std::string target_version;             // 目标版本号
    std::string description;                // 升级说明
    uint32_t timeout_seconds;               // 超时时间（秒）
    
    // 车辆信息
    std::string vin;                        // 车辆VIN
    std::vector<ECUId> ecu_list;            // ECU列表
    
    // 升级策略
    UpgradeStrategy strategy;               // 升级策略
    std::vector<DownloadTask> download_tasks;
    InstallPolicy install_policy;
    
    // 元数据
    uint64_t package_size;                  // 包总大小
    std::string package_hash;               // 包哈希值
    std::string signature;                  // 数字签名
    
    // 构造函数
    UpgradeTask() : timeout_seconds(3600), package_size(0) {}
    
    // 获取任务信息
    std::string toString() const;
    
    // 验证任务合法性
    bool isValid() const;
};

} // namespace ota

#endif // OTA_DATA_STRUCTURES_UPGRADE_TASK_H
