#ifndef EVENT_BUS_H
#define EVENT_BUS_H

#include <functional>
#include <map>
#include <vector>
#include <memory>
#include <string>

namespace ota {

// ==================== 事件定义 ====================

// 基础错误事件
struct ErrorEvent {
    int error_code;
    std::string error_message;
    std::string source;  // 哪个状态发来的 (e.g., "DOWNLOADING", "VERIFYING")
    long timestamp;
};

// 特定错误事件（继承自ErrorEvent）
struct DownloadErrorEvent : public ErrorEvent {
    int retry_count = 0;
};

struct VerifyErrorEvent : public ErrorEvent {
    std::string verify_phase;  // "HASH", "DECRYPT", "SIGNATURE"
};

struct UdsErrorEvent : public ErrorEvent {
    int uds_command;
};

struct InstallErrorEvent : public ErrorEvent {
    int ecu_index = 0;
};

// ==================== 监听器接口 ====================

class IErrorListener {
public:
    virtual ~IErrorListener() = default;
    
    virtual void onDownloadError(const DownloadErrorEvent& event) {}
    virtual void onVerifyError(const VerifyErrorEvent& event) {}
    virtual void onUdsError(const UdsErrorEvent& event) {}
    virtual void onInstallError(const InstallErrorEvent& event) {}
    virtual void onGenericError(const ErrorEvent& event) {}
};

// ==================== 错误通知总线 (ErrorBus / ErrorNotifier) ====================
// ⚠️  职责说明（量产关键）：
//   - EventBus 的用途是"错误观察者通知"，不是"状态机事件总线"
//   - 状态机事件（START_UPGRADE / DOWNLOAD_SUCCESS 等）通过 ctx.postEvent() 走队列
//   - EventBus 只转发错误类通知给 ErrorListener（日志 / 持久化 / 上报）
//   - ErrorListener 再通过回调决定是否触发 state_machine_callback (postEvent)
//
// 数据流：
//   State::do_action() 
//     → event_bus->publishXxxError()          [错误通知]
//     → ErrorListener::onXxxError()            [错误处理]
//     → state_machine_callback(FATAL_FAIL)    [状态转移触发]
//     → ctx.postEvent(event)                  [入队]
//
// 注意：不要用 EventBus 发送普通状态迁移事件
class EventBus {
private:
    std::vector<std::shared_ptr<IErrorListener>> listeners;

public:
    // 订阅错误事件
    void subscribe(std::shared_ptr<IErrorListener> listener) {
        listeners.push_back(listener);
    }
    
    // 发布下载错误
    void publishDownloadError(const DownloadErrorEvent& event) {
        for (auto& listener : listeners) {
            listener->onDownloadError(event);
        }
    }
    
    // 发布验证错误
    void publishVerifyError(const VerifyErrorEvent& event) {
        for (auto& listener : listeners) {
            listener->onVerifyError(event);
        }
    }
    
    // 发布UDS错误
    void publishUdsError(const UdsErrorEvent& event) {
        for (auto& listener : listeners) {
            listener->onUdsError(event);
        }
    }
    
    // 发布安装错误
    void publishInstallError(const InstallErrorEvent& event) {
        for (auto& listener : listeners) {
            listener->onInstallError(event);
        }
    }
    
    // 发布通用错误
    void publishGenericError(const ErrorEvent& event) {
        for (auto& listener : listeners) {
            listener->onGenericError(event);
        }
    }
};

} // namespace ota

#endif // EVENT_BUS_H
