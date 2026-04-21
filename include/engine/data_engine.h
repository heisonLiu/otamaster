#pragma once

#include <string>
#include <vector>
#include "../models/task.h"

namespace ota::engine {

// ==================== 数据引擎 ====================
// 职责：版本比较、依赖解析、包选择等数据处理
class DataEngine {
public:
    // 版本匹配结果
    struct VersionMatch {
        bool match;
        std::string reason;
    };
    
    // 依赖图结果
    struct DependencyGraph {
        std::vector<ECUInfo> install_order;  // ECU安装顺序
        bool has_cycle;                      // 是否有循环依赖
    };
    
    // 比较版本号（Mock实现）
    VersionMatch compareVersions(const std::string& current_ver, 
                                  const std::string& target_ver);
    
    // 解析依赖关系（Mock实现）
    DependencyGraph resolveDependencies(const std::vector<ECUInfo>& ecu_list);
    
    // 选择升级包（整包/差分包）（Mock实现）
    PackageInfo selectPackage(const UpgradeTask& task, const ECUInfo& ecu);
    
    // 计算预计耗时（Mock实现）
    int estimateUpgradeTime(const std::vector<ECUInfo>& ecu_list);
};

} // namespace ota::engine
