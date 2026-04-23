#ifndef ERROR_LISTENER_H
#define ERROR_LISTENER_H

#include "include/core/event_bus.h"
#include "include/utils/storage_manager.h"
#include "include/utils/logger.h"
#include <memory>
#include <functional>

namespace ota {

// 前向声明
class ReportService;
enum class Event;
class StateMachine;

// ==================== 统一错误处理监听器 ====================

class ErrorListener : public IErrorListener {
private:
    std::shared_ptr<utils::StorageManager> storage;
    utils::Logger* logger;
    std::shared_ptr<ReportService> reporter;
    std::function<void(Event)> state_machine_callback;
    int error_count = 0;

public:
    ErrorListener(
        std::shared_ptr<utils::StorageManager> storage,
        utils::Logger* logger,
        std::shared_ptr<ReportService> reporter = nullptr);
    
    virtual ~ErrorListener() = default;
    
    // 设置状态机回调（用于转移）
    void setStateMachineCallback(std::function<void(Event)> cb) {
        state_machine_callback = cb;
    }
    
    // 实现ErrorListener接口
    void onDownloadError(const DownloadErrorEvent& event) override;
    void onVerifyError(const VerifyErrorEvent& event) override;
    void onUdsError(const UdsErrorEvent& event) override;
    void onInstallError(const InstallErrorEvent& event) override;
    void onGenericError(const ErrorEvent& event) override;
    
    // 通用错误处理
    void handleError(const ErrorEvent& event);
    
    int getErrorCount() const { return error_count; }
};

} // namespace ota

#endif // ERROR_LISTENER_H
