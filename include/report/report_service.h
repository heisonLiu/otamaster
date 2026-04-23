#ifndef REPORT_SERVICE_H
#define REPORT_SERVICE_H

#include <string>
#include <vector>
#include <memory>

namespace ota {

// Forward declaration
class ProtocolManager;

// Report data structures
struct VehicleStateReport {
    std::string upgrade_state;      // "Check_Successed", "Download_Ing", etc.
    std::string upgrade_desc;       // Error description or "0" for success
    std::string baseline_version;   // Current vehicle version
    std::string vehicle_display_version;  // Display version
};

struct EcuProgress {
    std::string ecu_request_id;     // ECU ID like "0x0302"
    std::string ecu_sw_module_id;   // ECU 软件模块 ID
    std::string composite_key;      // 组合 Key（合规字段）
    std::string composite_value;    // 组合 Value（合规字段）
    int progress_type = 1;          // 1=下载进度, 3=安装进度
    int progress;                   // 0-100
};

struct ProgressReport {
    int overall_progress_type;      // 1 = percentage
    int overall_progress;           // 0-100
    std::vector<EcuProgress> ecu_progress_list;
};

struct EcuState {
    std::string ecu_request_id;
    std::string ecu_sw_module_id;
    std::string composite_key;      // 组合 Key（合规字段）
    std::string composite_value;    // 组合 Value（合规字段）
    std::string ecu_state;          // "Download_Ing", "Install_Successed", etc.
    std::string result_code;        // "0" for success
    std::string current_version;
    std::string target_version;
    long long start_time = 0;       // 阶段开始时间（毫秒时间戳）
    long long end_time = 0;         // 阶段结束时间（毫秒时间戳）
};

struct EcuStateReport {
    std::vector<EcuState> ecu_state_list;
};

struct OtaEvent {
    std::string event_id;           // "OTA_DOWNLOAD_START", etc.
    int event_level;                // 1=TRACE, 2=DEBUG, 3=INFO, 4=WARN, 5=ERROR
    std::string event_desc;
    long long event_time;
};

struct EventReport {
    std::vector<OtaEvent> events;
};

class ReportService {
public:
    explicit ReportService(std::shared_ptr<ProtocolManager> protocol_mgr);
    ~ReportService();

    /**
     * Report vehicle state
     * @param report: Vehicle state report data
     * @return true if successful
     */
    bool reportVehicleState(const VehicleStateReport& report);

    /**
     * Report ECU state
     * @param report: ECU state report data
     * @return true if successful
     */
    bool reportEcuState(const EcuStateReport& report);

    /**
     * Report progress
     * @param report: Progress report data
     * @return true if successful
     */
    bool reportProgress(const ProgressReport& report);

    /**
     * Report events
     * @param report: Event report data
     * @return true if successful
     */
    bool reportEvent(const EventReport& report);

private:
    std::shared_ptr<ProtocolManager> protocol_mgr_;

    /**
     * Convert vehicle state report to JSON
     */
    std::string vehicleStateToJson(const VehicleStateReport& report);

    /**
     * Convert ECU state report to JSON
     */
    std::string ecuStateToJson(const EcuStateReport& report);

    /**
     * Convert progress report to JSON
     */
    std::string progressToJson(const ProgressReport& report);

    /**
     * Convert event report to JSON
     */
    std::string eventToJson(const EventReport& report);
};

}  // namespace ota

#endif  // REPORT_SERVICE_H
