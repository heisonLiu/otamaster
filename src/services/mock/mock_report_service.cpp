// ==================== 模拟上报服务实现 ====================
// 职责：模拟向云平台上报升级进度和结果
// 用途：Phase 1测试，避免真实网络请求
// 日志：记录上报信息

#include "include/services/mock/mock_report_service.h"
#include "include/utils/logger.h"

namespace ota::services {

bool MockReportService::reportProgress(const std::string& session_id, int progress, const std::string& current_state) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockReportService::reportProgress] Reporting progress");
    logger.info("  - Session ID: " + session_id);
    logger.info("  - Progress: " + std::to_string(progress) + "%");
    logger.info("  - Current State: " + current_state);
    return true;
}

bool MockReportService::reportResult(const std::string& session_id, bool success, ErrorCode error_code, const std::string& error_msg) {
    auto& logger = ota::utils::Logger::getInstance();
    logger.info("[MockReportService::reportResult] Reporting upgrade result");
    logger.info("  - Session ID: " + session_id);
    logger.info("  - Success: " + std::string(success ? "true" : "false"));
    logger.info("  - Error Code: " + std::to_string(static_cast<int>(error_code)));
    logger.info("  - Error Message: " + error_msg);
    return true;
}

} // namespace ota::services
