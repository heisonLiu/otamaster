#pragma once

namespace ota {

// ==================== 错误码 ====================
enum class ErrorCode {
    // 成功
    SUCCESS = 20000,
    NO_UPGRADE_AVAILABLE = 20001,
    CONFIG_UPDATE_REQUIRED = 20002,
    
    // 客户端错误
    INVALID_PARAMETERS = 40001,
    JSON_PARSE_ERROR = 40002,
    SIGNATURE_VERIFICATION_FAILED = 40003,
    DEVICE_NOT_FOUND = 40004,
    FREQUENT_REQUEST_REJECTED = 40005,
    
    // 服务端错误
    INTERNAL_SERVER_ERROR = 50000,
    DATABASE_ERROR = 50001,
    EXTERNAL_SERVICE_ERROR = 50002,
    
    // 业务错误
    TASK_INVALID = 60000,
    TASK_CANCELED = 60001,
    TASK_EXPIRED = 60002,
    
    // 本地错误
    PRECHECK_FAILED = 70001,
    DOWNLOAD_FAILED = 70002,
    VERIFICATION_FAILED = 70003,
    INSTALL_FAILED = 70004,
    ROLLBACK_FAILED = 70005,
    TIMEOUT_ERROR = 70006,
    NETWORK_ERROR = 70007,
    STORAGE_ERROR = 70008,
};

inline const char* error_code_string(ErrorCode code) {
    switch(code) {
        case ErrorCode::SUCCESS: return "SUCCESS";
        case ErrorCode::NO_UPGRADE_AVAILABLE: return "NO_UPGRADE_AVAILABLE";
        case ErrorCode::PRECHECK_FAILED: return "PRECHECK_FAILED";
        case ErrorCode::DOWNLOAD_FAILED: return "DOWNLOAD_FAILED";
        case ErrorCode::VERIFICATION_FAILED: return "VERIFICATION_FAILED";
        case ErrorCode::INSTALL_FAILED: return "INSTALL_FAILED";
        case ErrorCode::ROLLBACK_FAILED: return "ROLLBACK_FAILED";
        case ErrorCode::TIMEOUT_ERROR: return "TIMEOUT_ERROR";
        case ErrorCode::NETWORK_ERROR: return "NETWORK_ERROR";
        default: return "UNKNOWN_ERROR";
    }
}

} // namespace ota
