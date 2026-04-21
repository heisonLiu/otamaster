#pragma once

#include "request_response_dto.h"
#include "../models/task.h"

namespace ota::dto {

// ==================== DTO <-> Models 映射器 ====================

class Mapper {
public:
    // Request DTO → Models
    static ota::UpgradeTask toUpgradeTask(const CheckUpgradeResponse::Data& response_data);
    static ota::ECUInfo toECUInfo(const CheckUpgradeResponse::Data::ECUListItem& item);
    
    // Models → Request DTO
    static ReportRequest toReportRequest(const ota::ReportInfo& report);
    static CheckUpgradeRequest toCheckUpgradeRequest(const ota::SyncRequest& sync_req);
    
    // 验证DTO有效性
    static bool validateAuthRequest(const AuthRequest& req);
    static bool validateCheckUpgradeRequest(const CheckUpgradeRequest& req);
    static bool validateReportRequest(const ReportRequest& req);
};

} // namespace ota::dto
