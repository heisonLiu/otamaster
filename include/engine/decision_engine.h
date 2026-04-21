#pragma once

#include <string>
#include <vector>
#include "../models/task.h"
#include "../enums/error_code.h"

namespace ota::engine {

// ==================== 决策引擎 ====================
// 职责：判断系统状态、检测前置条件、决定下一步行动
class DecisionEngine {
public:
    // 决策结果
    struct Decision {
        bool can_proceed;                // 是否可继续
        ErrorCode error_code;            // 错误码
        std::string error_msg;           // 错误信息
        
        Decision() : can_proceed(true), error_code(ErrorCode::SUCCESS) {}
    };
    
    // 检测前置条件（Mock实现）
    Decision checkPreconditions(const UpgradeTask& task);
    
    // 验证软件包完整性（Mock实现）
    Decision verifyPackage(const PackageInfo& pkg);
    
    // 检测安装前置条件（Mock实现）
    Decision checkInstallPreconditions(const UpgradeTask& task);
    
    // 决定是否应该回滚（Mock实现）
    Decision shouldRollback(const UpgradeTask& task, int current_progress);
};

} // namespace ota::engine
