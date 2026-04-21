#pragma once

#include <string>
#include "../../models/task.h"
#include "../../enums/error_code.h"

namespace ota::services {

// ==================== 上报服务接口 ====================
// 职责：上报升级进度、结果到云平台或本地存储
class IReportService {
public:
    virtual ~IReportService() = default;
    
    // 上报升级进度
    virtual bool reportProgress(const std::string& session_id, int progress, const std::string& current_state) = 0;
    
    // 上报升级结果
    virtual bool reportResult(const std::string& session_id, bool success, ErrorCode error_code, const std::string& error_msg) = 0;
};

} // namespace ota::services
