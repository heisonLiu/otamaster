#pragma once

#include <string>
#include <cstdint>

namespace ota {

// 上报请求 DTO（简化版，先实现必要字段）
class ReportRequest {
public:
    ReportRequest() = default;
    ~ReportRequest() = default;

    int64_t getTimestamp() const { return timestamp_; }
    void setTimestamp(int64_t ts) { timestamp_ = ts; }

    std::string getSessionId() const { return session_id_; }
    void setSessionId(const std::string& id) { session_id_ = id; }

    int64_t getTaskId() const { return task_id_; }
    void setTaskId(int64_t id) { task_id_ = id; }

    int64_t getStrategyId() const { return strategy_id_; }
    void setStrategyId(int64_t id) { strategy_id_ = id; }

    std::string getReportType() const { return report_type_; }
    void setReportType(const std::string& type) { report_type_ = type; }

    std::string getReportData() const { return report_data_; }
    void setReportData(const std::string& data) { report_data_ = data; }

private:
    int64_t timestamp_ = 0;
    std::string session_id_;
    int64_t task_id_ = -1;
    int64_t strategy_id_ = 0;
    std::string report_type_;  // VEHICLE_STATE_REPORT / ECU_STATE_REPORT / PROGRESS_REPORT / EVENT_REPORT
    std::string report_data_;
};

} // namespace ota
