#ifndef OTA_COMMON_TYPES_H
#define OTA_COMMON_TYPES_H

#include <string>
#include <cstdint>
#include <map>

namespace ota {

// ==================== 基础类型定义 ====================

// StateType: OTA系统状态（12种基础状态）
enum class StateType {
    IDLE,                      // 空闲
    CHECKING,                  // 前置检查
    WAIT_DOWNLOAD_CONFIRM,     // 等待用户确认下载
    DOWNLOADING,               // 下载中
    VERIFYING,                 // 校验中
    WAIT_INSTALL_CONFIRM,      // 等待用户确认安装
    INSTALLING,                // 升级中
    PAUSED,                    // 暂停
    ROLLBACK,                  // 回滚
    ERROR,                     // 错误
    DONE,                      // 完成
    CANCELLED,                 // 已取消
};

// StateType转字符串
inline const char* stateTypeToString(StateType state) {
    switch(state) {
        case StateType::IDLE:                   return "IDLE";
        case StateType::CHECKING:               return "CHECKING";
        case StateType::WAIT_DOWNLOAD_CONFIRM:  return "WAIT_DOWNLOAD_CONFIRM";
        case StateType::DOWNLOADING:            return "DOWNLOADING";
        case StateType::VERIFYING:              return "VERIFYING";
        case StateType::WAIT_INSTALL_CONFIRM:   return "WAIT_INSTALL_CONFIRM";
        case StateType::INSTALLING:             return "INSTALLING";
        case StateType::PAUSED:                 return "PAUSED";
        case StateType::ROLLBACK:               return "ROLLBACK";
        case StateType::ERROR:                  return "ERROR";
        case StateType::DONE:                   return "DONE";
        case StateType::CANCELLED:              return "CANCELLED";
        default:                                return "UNKNOWN_STATE";
    }
}

// ==================== 两层架构新枚举（Phase 4） ====================

// OtaMainState: 12个主要状态，代表升级的12个主要阶段
enum class OtaMainState {
    IDLE,                      // 空闲，等待升级任务
    CHECKING,                  // 前置检查（车况、版本、网络等）
    WAIT_DOWNLOAD_CONFIRM,     // 等待用户确认下载
    DOWNLOADING,               // 下载升级包
    VERIFYING,                 // 校验升级包（签名、完整性等）
    WAIT_INSTALL_CONFIRM,      // 等待用户确认安装
    INSTALLING,                // 安装升级（刷写ECU等）
    PAUSED,                    // 暂停（网络断开、条件不满足等）
    ROLLBACK,                  // 回滚（安装失败需要恢复）
    ERROR,                     // 错误状态，需要用户/系统决策
    DONE,                      // 完成（成功或最终失败）
    CANCELLED,                 // 已取消
};

inline const char* otaMainStateToString(OtaMainState state) {
    switch(state) {
        case OtaMainState::IDLE:                   return "IDLE";
        case OtaMainState::CHECKING:               return "CHECKING";
        case OtaMainState::WAIT_DOWNLOAD_CONFIRM:  return "WAIT_DOWNLOAD_CONFIRM";
        case OtaMainState::DOWNLOADING:            return "DOWNLOADING";
        case OtaMainState::VERIFYING:              return "VERIFYING";
        case OtaMainState::WAIT_INSTALL_CONFIRM:   return "WAIT_INSTALL_CONFIRM";
        case OtaMainState::INSTALLING:             return "INSTALLING";
        case OtaMainState::PAUSED:                 return "PAUSED";
        case OtaMainState::ROLLBACK:               return "ROLLBACK";
        case OtaMainState::ERROR:                  return "ERROR";
        case OtaMainState::DONE:                   return "DONE";
        case OtaMainState::CANCELLED:              return "CANCELLED";
        default:                                   return "UNKNOWN_MAIN_STATE";
    }
}

// OtaSubState: 细节状态，跟踪每个MainState内的具体进展
enum class OtaSubState {
    NONE = 0,
    
    // CHECKING
    CHECK_REQUESTING = 10,
    CHECK_RESPONSE_WAITING = 11,
    
    // DOWNLOADING
    DOWNLOAD_PREPARE = 20,
    DOWNLOAD_IN_PROGRESS = 21,
    DOWNLOAD_PAUSED = 22,
    DOWNLOAD_FINISHED = 23,
    
    // VERIFYING
    PACKAGE_VERIFYING = 30,
    PACKAGE_DECRYPTING = 31,
    PACKAGE_UNPACKING = 32,
    PACKAGE_SIGNATURE_VERIFYING = 33,
    
    // INSTALLING
    INSTALL_PREPARE = 40,
    ENTER_OTA_MODE = 41,
    TRANSFER_IN_PROGRESS = 42,
    ECU_FLASHING = 43,
    ECU_ACTIVATING = 44,
    
    // ROLLBACK
    ROLLBACK_PREPARE = 50,
    ROLLBACK_IN_PROGRESS = 51,
    
    // COMPLETE
    TASK_COMPLETED = 60,
};

inline const char* otaSubStateToString(OtaSubState state) {
    switch(state) {
        case OtaSubState::NONE:                      return "NONE";
        case OtaSubState::CHECK_REQUESTING:          return "CHECK_REQUESTING";
        case OtaSubState::CHECK_RESPONSE_WAITING:    return "CHECK_RESPONSE_WAITING";
        case OtaSubState::DOWNLOAD_PREPARE:          return "DOWNLOAD_PREPARE";
        case OtaSubState::DOWNLOAD_IN_PROGRESS:      return "DOWNLOAD_IN_PROGRESS";
        case OtaSubState::DOWNLOAD_PAUSED:           return "DOWNLOAD_PAUSED";
        case OtaSubState::DOWNLOAD_FINISHED:         return "DOWNLOAD_FINISHED";
        case OtaSubState::PACKAGE_VERIFYING:         return "PACKAGE_VERIFYING";
        case OtaSubState::PACKAGE_DECRYPTING:        return "PACKAGE_DECRYPTING";
        case OtaSubState::PACKAGE_UNPACKING:         return "PACKAGE_UNPACKING";
        case OtaSubState::PACKAGE_SIGNATURE_VERIFYING: return "PACKAGE_SIGNATURE_VERIFYING";
        case OtaSubState::INSTALL_PREPARE:           return "INSTALL_PREPARE";
        case OtaSubState::ENTER_OTA_MODE:            return "ENTER_OTA_MODE";
        case OtaSubState::TRANSFER_IN_PROGRESS:      return "TRANSFER_IN_PROGRESS";
        case OtaSubState::ECU_FLASHING:              return "ECU_FLASHING";
        case OtaSubState::ECU_ACTIVATING:            return "ECU_ACTIVATING";
        case OtaSubState::ROLLBACK_PREPARE:          return "ROLLBACK_PREPARE";
        case OtaSubState::ROLLBACK_IN_PROGRESS:      return "ROLLBACK_IN_PROGRESS";
        case OtaSubState::TASK_COMPLETED:            return "TASK_COMPLETED";
        default:                                     return "UNKNOWN_SUB_STATE";
    }
}

// PauseReason: 暂停的原因
enum class PauseReason {
    USER_REQUEST = 0,           // 用户请求暂停
    NETWORK_LOST = 1,           // 网络断开
    CONDITION_NOT_MET = 2,      // 条件不满足（速度/SOC/档位等）
    VEHICLE_POWER_OFF = 3,      // 车辆熄火
    LOW_BATTERY = 4,            // 电池低电量
    HIGH_SPEED = 5,             // 高速行驶
    CLOUD_TASK_INVALID = 6,     // 云端任务失效
    WAITING_WIFI = 7,           // 等待WiFi（选择WiFi下载）
};

inline const char* pauseReasonToString(PauseReason reason) {
    switch(reason) {
        case PauseReason::USER_REQUEST:         return "USER_REQUEST";
        case PauseReason::NETWORK_LOST:         return "NETWORK_LOST";
        case PauseReason::CONDITION_NOT_MET:    return "CONDITION_NOT_MET";
        case PauseReason::VEHICLE_POWER_OFF:    return "VEHICLE_POWER_OFF";
        case PauseReason::LOW_BATTERY:          return "LOW_BATTERY";
        case PauseReason::HIGH_SPEED:           return "HIGH_SPEED";
        case PauseReason::CLOUD_TASK_INVALID:   return "CLOUD_TASK_INVALID";
        case PauseReason::WAITING_WIFI:         return "WAITING_WIFI";
        default:                                return "UNKNOWN_PAUSE_REASON";
    }
}

// FinalResult: 升级的最终结果（11种）
enum class FinalResult {
    SUCCESS = 0,                // 升级成功
    CANCELLED_BY_USER = 1,      // 用户取消
    CANCELLED_BY_TIMEOUT = 2,   // 超时取消
    CANCELLED_BY_CLOUD = 3,     // 云端取消
    FAILED = 4,                 // 通用失败
    VERIFY_FAILED = 5,          // 校验失败
    DOWNLOAD_FAILED = 6,        // 下载失败
    INSTALL_FAILED = 7,         // 安装失败
    ROLLBACK_SUCCESS = 8,       // 回滚成功
    ROLLBACK_FAILED = 9,        // 回滚失败
    TASK_EXPIRED = 10,          // 任务过期
};

inline const char* finalResultToString(FinalResult result) {
    switch(result) {
        case FinalResult::SUCCESS:              return "SUCCESS";
        case FinalResult::CANCELLED_BY_USER:    return "CANCELLED_BY_USER";
        case FinalResult::CANCELLED_BY_TIMEOUT: return "CANCELLED_BY_TIMEOUT";
        case FinalResult::CANCELLED_BY_CLOUD:   return "CANCELLED_BY_CLOUD";
        case FinalResult::FAILED:               return "FAILED";
        case FinalResult::VERIFY_FAILED:        return "VERIFY_FAILED";
        case FinalResult::DOWNLOAD_FAILED:      return "DOWNLOAD_FAILED";
        case FinalResult::INSTALL_FAILED:       return "INSTALL_FAILED";
        case FinalResult::ROLLBACK_SUCCESS:     return "ROLLBACK_SUCCESS";
        case FinalResult::ROLLBACK_FAILED:      return "ROLLBACK_FAILED";
        case FinalResult::TASK_EXPIRED:         return "TASK_EXPIRED";
        default:                                return "UNKNOWN_RESULT";
    }
}

// CloudReportState: 映射到云端API的状态（16种）
enum class CloudReportState {
    CHECK_ING = 0,
    CHECK_FAILED = 1,
    DOWNLOAD_ING = 2,
    DOWNLOAD_PAUSED = 3,
    DOWNLOAD_FAILED = 4,
    DOWNLOAD_COMPLETED = 5,
    TRANSFER_ING = 6,
    TRANSFER_FAILED = 7,
    INSTALL_ING = 8,
    INSTALL_FAILED = 9,
    INSTALL_SUCCESSED = 10,
    INSTALL_SCHEDULED = 11,
    INSTALL_CONDITIONS_NOT_MET = 12,
    ROLLBACK_ING = 13,
    ROLLBACK_SUCCESSED = 14,
    ROLLBACK_FAILED = 15,
};

inline const char* cloudReportStateToString(CloudReportState state) {
    switch(state) {
        case CloudReportState::CHECK_ING:                   return "Check_Ing";
        case CloudReportState::CHECK_FAILED:                return "Check_Failed";
        case CloudReportState::DOWNLOAD_ING:                return "Download_Ing";
        case CloudReportState::DOWNLOAD_PAUSED:             return "Download_Paused";
        case CloudReportState::DOWNLOAD_FAILED:             return "Download_Failed";
        case CloudReportState::DOWNLOAD_COMPLETED:          return "Download_Completed";
        case CloudReportState::TRANSFER_ING:                return "Transfer_Ing";
        case CloudReportState::TRANSFER_FAILED:             return "Transfer_Failed";
        case CloudReportState::INSTALL_ING:                 return "Install_Ing";
        case CloudReportState::INSTALL_FAILED:              return "Install_Failed";
        case CloudReportState::INSTALL_SUCCESSED:           return "Install_Successed";
        case CloudReportState::INSTALL_SCHEDULED:           return "Install_Scheduled";
        case CloudReportState::INSTALL_CONDITIONS_NOT_MET:  return "Install_Conditions_Not_Met";
        case CloudReportState::ROLLBACK_ING:                return "Rollback_Ing";
        case CloudReportState::ROLLBACK_SUCCESSED:          return "Rollback_Successed";
        case CloudReportState::ROLLBACK_FAILED:             return "Rollback_Failed";
        default:                                            return "Unknown_State";
    }
}

// ==================== 其他结构体（保留） ====================

// ECU标识
struct ECUId {
    std::string node_id;    // ECU节点ID（如 "TCU", "MCU"）
    uint8_t address;        // ECU地址
    std::string version;    // 当前版本

    ECUId() = default;
    ECUId(const std::string& id, uint8_t addr, const std::string& ver)
        : node_id(id), address(addr), version(ver) {}
};

// 升级策略类型（enum）
enum class UpgradeStrategyType {
    SILENT,             // 静默升级
    MANDATORY,          // 强制升级
    SCHEDULED,          // 预约升级
};

// 前置条件检查结果
struct PreconditionCheckResult {
    bool passed;
    std::string reason;
    uint32_t error_code;

    PreconditionCheckResult() : passed(true), error_code(0) {}
};

} // namespace ota

#endif // OTA_COMMON_TYPES_H
