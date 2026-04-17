#ifndef OTA_COMMON_EVENTS_H
#define OTA_COMMON_EVENTS_H

namespace ota {

// ==================== 事件定义 ====================
enum class Event {
    // 接入层事件
    CLOUD_TASK,                // 云端下发升级任务
    CLOUD_CANCEL,             // 云端取消升级
    
    // 前置检查事件
    PRECHECK_START,           // 开始前置检查
    PRECHECK_SUCCESS,         // 前置检查通过
    PRECHECK_FAIL,            // 前置检查失败
    
    // 下载事件
    DOWNLOAD_START,           // 开始下载
    DOWNLOAD_SUCCESS,         // 下载成功
    DOWNLOAD_FAIL,            // 下载失败
    DOWNLOAD_TIMEOUT,         // 下载超时
    
    // 校验事件
    VERIFY_START,             // 开始校验
    VERIFY_SUCCESS,           // 校验通过
    VERIFY_FAIL,              // 校验失败
    
    // 升级事件
    INSTALL_START,            // 开始升级
    INSTALL_SUCCESS,          // 升级成功
    INSTALL_FAIL,             // 升级失败
    INSTALL_TIMEOUT,          // 升级超时
    
    // 用户交互事件
    USER_CONFIRM,             // 用户确认
    USER_CANCEL,              // 用户取消
    
    // 系统事件
    ROLLBACK_START,           // 开始回滚
    ROLLBACK_SUCCESS,         // 回滚成功
    ROLLBACK_FAIL,            // 回滚失败
    RETRY,                    // 重试
    PAUSE,                    // 暂停
    RESUME,                   // 恢复
};

} // namespace ota

#endif // OTA_COMMON_EVENTS_H
