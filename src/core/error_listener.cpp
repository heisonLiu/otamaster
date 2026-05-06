#include "include/core/error_listener.h"
#include "include/common/events.h"
#include "include/report/report_service.h"
#include <iostream>
#include <ctime>

namespace ota {

ErrorListener::ErrorListener(
    std::shared_ptr<utils::StorageManager> storage,
    utils::Logger* logger,
    std::shared_ptr<ReportService> reporter)
    : storage(storage), logger(logger), reporter(reporter) {
    std::cout << "[ERROR_LISTENER] Initialized" << std::endl;
}

void ErrorListener::handleError(const ErrorEvent& event) {
    error_count++;
    
    std::cout << "[ERROR_LISTENER] Handling error #" << error_count << std::endl;
    
    // Step 1: 保存错误信息到存储
    if (storage) {
        utils::ErrorRecord record;
        record.error_code = event.error_code;
        record.error_message = event.error_message;
        record.source = event.source;
        record.retry_count = 0;
        record.timestamp = time(nullptr);
        
        if (!storage->saveError(record)) {
            std::cerr << "[ERROR_LISTENER] Failed to save error to storage" << std::endl;
        }
    }
    
    // Step 2: 记录日志
    if (logger) {
        std::string log_msg = "[" + event.source + "] Error " + 
                             std::to_string(event.error_code) + ": " + 
                             event.error_message;
        logger->error(log_msg);
    }
    
    // Step 3: 上报错误到云端 (as an event)
    if (reporter) {
        EventReport report;
        OtaEvent e;
        e.event_id = "OTA_ERROR_" + event.source;
        e.event_level = 5;  // ERROR level
        e.event_desc = event.error_message;
        e.event_time = time(nullptr) * 1000;  // milliseconds
        report.events.push_back(e);
        
        reporter->reportEvent(report);
    }
    
    std::cout << "[ERROR_LISTENER] Error handled - code:" << event.error_code
              << " source:" << event.source << std::endl;
}

void ErrorListener::onDownloadError(const DownloadErrorEvent& event) {
    std::cout << "[ERROR_LISTENER] Download error detected" << std::endl;
    handleError(event);  // 只做副作用：存储+日志+云端上报
    // 状态转移由 DownloadingState 直接 postEvent 决定，不在此处路由
}

void ErrorListener::onVerifyError(const VerifyErrorEvent& event) {
    std::cout << "[ERROR_LISTENER] Verify error detected in phase: " << event.verify_phase << std::endl;
    handleError(event);  // 只做副作用：存储+日志+云端上报
    // 状态转移由 VerifyingState 直接 postEvent 决定，不在此处路由
}

void ErrorListener::onUdsError(const UdsErrorEvent& event) {
    std::cout << "[ERROR_LISTENER] UDS error detected" << std::endl;
    handleError(event);  // 只做副作用：存储+日志+云端上报
    // 状态转移由 InstallingState 直接 postEvent 决定，不在此处路由
}

void ErrorListener::onInstallError(const InstallErrorEvent& event) {
    std::cout << "[ERROR_LISTENER] Install error detected on ECU #" << event.ecu_index << std::endl;
    handleError(event);  // 只做副作用：存储+日志+云端上报
    // 状态转移由 InstallingState 直接 postEvent 决定，不在此处路由
}

void ErrorListener::onGenericError(const ErrorEvent& event) {
    std::cout << "[ERROR_LISTENER] Generic error detected from: " << event.source << std::endl;
    handleError(event);  // 只做副作用：存储+日志+云端上报
    // 状态转移由各 State 自己 postEvent 决定，不在此处做字符串路由
}

} // namespace ota
