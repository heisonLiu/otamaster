#ifndef OTA_COMMON_EVENTS_H
#define OTA_COMMON_EVENTS_H

namespace ota {

// ==================== 简化版事件定义 (~35个) ====================
enum class Event {
    // ==================== 启动事件 ====================
    START_UPGRADE = 0,                 // 启动升级流程
    
    // ==================== 检查阶段事件 ====================
    CHECK_SUCCESS = 1,                 // 前置检查通过
    CHECK_FAIL = 2,                    // 前置检查失败
    
    // ==================== 下载确认事件 ====================
    USER_CONFIRM_DOWNLOAD = 10,        // 用户确认下载
    USER_CANCEL = 20,                  // 用户取消（通用）
    DOWNLOAD_CONFIRM_TIMEOUT = 70,     // 下载确认超时
    
    // ==================== 下载阶段事件 ====================
    DOWNLOAD_SUCCESS = 30,             // 下载成功
    DOWNLOAD_RETRYABLE_FAIL = 31,      // 可重试的下载失败（网络等）
    DOWNLOAD_FATAL_FAIL = 32,          // 不可重试的下载失败（无效包等）
    DOWNLOAD_PROGRESS = 33,            // 下载进度推进（自循环驱动，每步推进一次）
    
    // ==================== 校验阶段事件 ====================
    VERIFY_SUCCESS = 40,               // 校验成功
    VERIFY_RETRYABLE_FAIL = 41,        // 可重试的校验失败（重新下载）
    VERIFY_FATAL_FAIL = 42,            // 不可重试的校验失败（签名错误）
    
    // ==================== 安装确认事件 ====================
    USER_CONFIRM_INSTALL = 11,         // 用户确认安装
    INSTALL_CONFIRM_TIMEOUT = 71,      // 安装确认超时
    
    // ==================== 安装阶段事件 ====================
    INSTALL_SUCCESS = 50,              // 安装成功
    INSTALL_RETRYABLE_FAIL = 51,       // 可重试的安装失败（单个ECU失败）
    INSTALL_FATAL_FAIL = 52,           // 不可重试的安装失败（系统错误）
    
    // ==================== 回滚阶段事件 ====================
    ROLLBACK_SUCCESS = 60,             // 回滚成功
    ROLLBACK_FAIL = 61,                // 回滚失败
    
    // ==================== 用户交互事件 ====================
    USER_PAUSE = 21,                   // 用户暂停
    USER_RESUME = 22,                  // 用户恢复
    
    // ==================== 条件事件 ====================
    CONDITION_NOT_MET = 80,            // 条件不满足
    CONDITION_RECOVERED = 81,          // 条件恢复
    
    // ==================== 云端事件 ====================
    TASK_INVALID = 90,                 // 任务无效（云端）
    TASK_CANCELLED_BY_CLOUD = 91,      // 云端取消
    TASK_EXPIRED = 92,                 // 任务过期
    
    // ==================== 网络事件 ====================
    NETWORK_LOST = 100,                // 网络断开
    NETWORK_RECOVERED = 101,           // 网络恢复
    
    // ==================== 其他事件 ====================
    SCHEDULE_TRIGGERED = 110,          // 预约触发
    RETRY = 120,                       // 重试
    AUTO_CLEANUP = 200,                // 自动清理（DONE/CANCELLED触发回IDLE）
};

// 错误事件分类
enum class ErrorSeverity {
    RETRYABLE,   // 可重试
    FATAL,       // 不可重试
};

// ==================== 事件转字符串（用于日志） ====================
inline const char* eventToString(Event event) {
    switch(event) {
        case Event::START_UPGRADE:              return "START_UPGRADE";
        case Event::CHECK_SUCCESS:              return "CHECK_SUCCESS";
        case Event::CHECK_FAIL:                 return "CHECK_FAIL";
        case Event::USER_CONFIRM_DOWNLOAD:     return "USER_CONFIRM_DOWNLOAD";
        case Event::USER_CANCEL:                return "USER_CANCEL";
        case Event::DOWNLOAD_CONFIRM_TIMEOUT:  return "DOWNLOAD_CONFIRM_TIMEOUT";
        case Event::DOWNLOAD_SUCCESS:           return "DOWNLOAD_SUCCESS";
        case Event::DOWNLOAD_RETRYABLE_FAIL:   return "DOWNLOAD_RETRYABLE_FAIL";
        case Event::DOWNLOAD_FATAL_FAIL:       return "DOWNLOAD_FATAL_FAIL";
        case Event::DOWNLOAD_PROGRESS:         return "DOWNLOAD_PROGRESS";
        case Event::VERIFY_SUCCESS:             return "VERIFY_SUCCESS";
        case Event::VERIFY_RETRYABLE_FAIL:     return "VERIFY_RETRYABLE_FAIL";
        case Event::VERIFY_FATAL_FAIL:         return "VERIFY_FATAL_FAIL";
        case Event::USER_CONFIRM_INSTALL:      return "USER_CONFIRM_INSTALL";
        case Event::INSTALL_CONFIRM_TIMEOUT:   return "INSTALL_CONFIRM_TIMEOUT";
        case Event::INSTALL_SUCCESS:            return "INSTALL_SUCCESS";
        case Event::INSTALL_RETRYABLE_FAIL:    return "INSTALL_RETRYABLE_FAIL";
        case Event::INSTALL_FATAL_FAIL:        return "INSTALL_FATAL_FAIL";
        case Event::ROLLBACK_SUCCESS:           return "ROLLBACK_SUCCESS";
        case Event::ROLLBACK_FAIL:              return "ROLLBACK_FAIL";
        case Event::USER_PAUSE:                 return "USER_PAUSE";
        case Event::USER_RESUME:                return "USER_RESUME";
        case Event::CONDITION_NOT_MET:          return "CONDITION_NOT_MET";
        case Event::CONDITION_RECOVERED:        return "CONDITION_RECOVERED";
        case Event::TASK_INVALID:               return "TASK_INVALID";
        case Event::TASK_CANCELLED_BY_CLOUD:    return "TASK_CANCELLED_BY_CLOUD";
        case Event::TASK_EXPIRED:               return "TASK_EXPIRED";
        case Event::NETWORK_LOST:               return "NETWORK_LOST";
        case Event::NETWORK_RECOVERED:          return "NETWORK_RECOVERED";
        case Event::SCHEDULE_TRIGGERED:         return "SCHEDULE_TRIGGERED";
        case Event::RETRY:                      return "RETRY";
        case Event::AUTO_CLEANUP:               return "AUTO_CLEANUP";
        default:                                return "UNKNOWN_EVENT";
    }
}

} // namespace ota

#endif // OTA_COMMON_EVENTS_H
