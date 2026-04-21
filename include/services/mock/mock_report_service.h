#pragma once

#include "../interfaces/ireport_service.h"

namespace ota::services {

// ==================== 模拟上报服务 ====================
class MockReportService : public IReportService {
public:
    bool reportProgress(const std::string& session_id, int progress, const std::string& current_state) override;
    bool reportResult(const std::string& session_id, bool success, ErrorCode error_code, const std::string& error_msg) override;
};

} // namespace ota::services
