#include "include/report/report_service.h"
#include "include/protocol/protocol_manager.h"
#include <sstream>
#include <iomanip>
#include <iostream>

namespace ota {

ReportService::ReportService(std::shared_ptr<ProtocolManager> protocol_mgr)
    : protocol_mgr_(protocol_mgr) {}

ReportService::~ReportService() = default;

std::string ReportService::vehicleStateToJson(const VehicleStateReport& report) {
    std::stringstream ss;
    ss << "{"
        << "\"upgradeState\":\"" << report.upgrade_state << "\","
        << "\"upgradeDesc\":\"" << report.upgrade_desc << "\","
        << "\"baselineVersion\":\"" << report.baseline_version << "\","
        << "\"vehicleDisplayVersion\":\"" << report.vehicle_display_version << "\""
        << "}";
    return ss.str();
}

std::string ReportService::ecuStateToJson(const EcuStateReport& report) {
    std::stringstream ss;
    ss << "{"
        << "\"ecuStateList\":[";
    
    for (size_t i = 0; i < report.ecu_state_list.size(); i++) {
        const auto& ecu = report.ecu_state_list[i];
        if (i > 0) ss << ",";
        ss << "{"
            << "\"ecuRequestId\":\"" << ecu.ecu_request_id << "\","
            << "\"ecuSwModuleId\":\"" << ecu.ecu_sw_module_id << "\","
            << "\"compositeKey\":\"" << ecu.composite_key << "\","
            << "\"compositeValue\":\"" << ecu.composite_value << "\","
            << "\"ecuState\":\"" << ecu.ecu_state << "\","
            << "\"resultCode\":\"" << ecu.result_code << "\","
            << "\"currentVersion\":\"" << ecu.current_version << "\","
            << "\"targetVersion\":\"" << ecu.target_version << "\","
            << "\"startTime\":" << ecu.start_time << ","
            << "\"endTime\":" << ecu.end_time
            << "}";
    }
    
    ss << "]"
        << "}";
    return ss.str();
}

std::string ReportService::progressToJson(const ProgressReport& report) {
    std::stringstream ss;
    ss << "{"
        << "\"overallProgressType\":" << report.overall_progress_type << ","
        << "\"overallProgress\":" << report.overall_progress << ","
        << "\"ecuProgressList\":[";
    
    for (size_t i = 0; i < report.ecu_progress_list.size(); i++) {
        const auto& ecu = report.ecu_progress_list[i];
        if (i > 0) ss << ",";
        ss << "{"
            << "\"ecuRequestId\":\"" << ecu.ecu_request_id << "\","
            << "\"ecuSwModuleId\":\"" << ecu.ecu_sw_module_id << "\","
            << "\"compositeKey\":\"" << ecu.composite_key << "\","
            << "\"compositeValue\":\"" << ecu.composite_value << "\","
            << "\"progressType\":" << ecu.progress_type << ","
            << "\"progress\":" << ecu.progress
            << "}";
    }
    
    ss << "]"
        << "}";
    return ss.str();
}

std::string ReportService::eventToJson(const EventReport& report) {
    std::stringstream ss;
    ss << "{"
        << "\"events\":[";
    
    for (size_t i = 0; i < report.events.size(); i++) {
        const auto& evt = report.events[i];
        if (i > 0) ss << ",";
        ss << "{"
            << "\"eventId\":\"" << evt.event_id << "\","
            << "\"eventLevel\":" << evt.event_level << ","
            << "\"eventDesc\":\"" << evt.event_desc << "\","
            << "\"eventTime\":" << evt.event_time
            << "}";
    }
    
    ss << "]"
        << "}";
    return ss.str();
}

bool ReportService::reportVehicleState(const VehicleStateReport& report) {
    std::cout << "[REPORT] Vehicle state: " << report.upgrade_state << std::endl;
    
    std::string json = vehicleStateToJson(report);
    return protocol_mgr_->report("VEHICLE_STATE_REPORT", json);
}

bool ReportService::reportEcuState(const EcuStateReport& report) {
    std::cout << "[REPORT] ECU state for " << report.ecu_state_list.size() << " ECUs" << std::endl;
    
    std::string json = ecuStateToJson(report);
    return protocol_mgr_->report("ECU_STATE_REPORT", json);
}

bool ReportService::reportProgress(const ProgressReport& report) {
    std::cout << "[REPORT] Progress: " << report.overall_progress << "%" << std::endl;
    
    std::string json = progressToJson(report);
    return protocol_mgr_->report("PROGRESS_REPORT", json);
}

bool ReportService::reportEvent(const EventReport& report) {
    std::cout << "[REPORT] Events: " << report.events.size() << " event(s)" << std::endl;
    
    std::string json = eventToJson(report);
    return protocol_mgr_->report("EVENT_REPORT", json);
}

}  // namespace ota
