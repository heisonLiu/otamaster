#pragma once

#include <memory>
#include <string>
#include <vector>
#include "../common/types.h"
#include "../common/events.h"
#include "../common/constants.h"
#include "../enums/error_code.h"
#include "../models/task.h"

namespace ota {

// 前置声明
class IState;
class StateMachine;
class UpgradeStrategy;
class DownloadPolicy;
class InstallPolicy;
class DisplayPolicy;

// ==================== OTA上下文（核心状态持有者） ====================
class OtaContext {
private:
    // 状态管理
    std::unique_ptr<IState> current_state;
    StateType current_type;
    const StateMachine& state_machine;
    
    // 任务信息
    std::unique_ptr<UpgradeTask> upgrade_task;
    std::string session_id;
    
    // 业务策略（从DTO映射而来）
    std::shared_ptr<UpgradeStrategy> upgrade_strategy;
    std::shared_ptr<DownloadPolicy> download_policy;
    std::shared_ptr<InstallPolicy> install_policy;
    std::shared_ptr<DisplayPolicy> display_policy;
    
    // 进度追踪
    int overall_progress;               // 0-100%
    int download_progress;
    int install_progress;
    
    // 错误状态
    ErrorCode last_error_code;
    std::string last_error_message;
    int retry_count;
    
    // 统计信息
    long start_time;                    // 升级开始时间
    long current_phase_start_time;      // 当前阶段开始时间
    
public:
    explicit OtaContext(const StateMachine& sm);
    ~OtaContext() = default;
    
    // ============ 状态转移 ============
    void changeState(std::unique_ptr<IState> new_state);
    void transitionTo(Event event);
    void postEvent(Event event);
    
    // ============ 状态查询 ============
    IState* getCurrentState() const { return current_state.get(); }
    StateType getCurrentStateType() const { return current_type; }
    const StateMachine& getStateMachine() const { return state_machine; }
    std::string getCurrentStateName() const;
    
    // ============ 任务管理 ============
    void setUpgradeTask(std::unique_ptr<UpgradeTask> task) {
        upgrade_task = std::move(task);
    }
    UpgradeTask* getUpgradeTask() const { return upgrade_task.get(); }
    const std::string& getSessionId() const { return session_id; }
    void setSessionId(const std::string& id) { session_id = id; }
    
    // ============ 进度追踪 ============
    int getOverallProgress() const { return overall_progress; }
    void setOverallProgress(int progress) { overall_progress = progress; }
    int getDownloadProgress() const { return download_progress; }
    void setDownloadProgress(int progress) { download_progress = progress; }
    int getInstallProgress() const { return install_progress; }
    void setInstallProgress(int progress) { install_progress = progress; }
    void resetProgress() {
        overall_progress = 0;
        download_progress = 0;
        install_progress = 0;
    }
    
    // ============ 错误管理 ============
    ErrorCode getLastErrorCode() const { return last_error_code; }
    void setErrorCode(ErrorCode code, const std::string& msg) {
        last_error_code = code;
        last_error_message = msg;
    }
    const std::string& getLastErrorMessage() const { return last_error_message; }
    void clearError() {
        last_error_code = ErrorCode::SUCCESS;
        last_error_message.clear();
    }
    
    // ============ 重试管理 ============
    int getRetryCount() const { return retry_count; }
    void incrementRetryCount() { retry_count++; }
    void resetRetryCount() { retry_count = 0; }
    bool canRetry() const { return retry_count < MAX_RETRY_COUNT; }
    
    // ============ 时间管理 ============
    long getStartTime() const { return start_time; }
    void setStartTime(long time) { start_time = time; }
    long getCurrentPhaseStartTime() const { return current_phase_start_time; }
    void setCurrentPhaseStartTime(long time) { current_phase_start_time = time; }
    
    // ============ 策略管理 ============
    void setUpgradeStrategy(std::shared_ptr<UpgradeStrategy> strategy) { upgrade_strategy = strategy; }
    std::shared_ptr<UpgradeStrategy> getUpgradeStrategy() const { return upgrade_strategy; }
    
    void setDownloadPolicy(std::shared_ptr<DownloadPolicy> policy) { download_policy = policy; }
    std::shared_ptr<DownloadPolicy> getDownloadPolicy() const { return download_policy; }
    
    void setInstallPolicy(std::shared_ptr<InstallPolicy> policy) { install_policy = policy; }
    std::shared_ptr<InstallPolicy> getInstallPolicy() const { return install_policy; }
    
    void setDisplayPolicy(std::shared_ptr<DisplayPolicy> policy) { display_policy = policy; }
    std::shared_ptr<DisplayPolicy> getDisplayPolicy() const { return display_policy; }
    
    // ============ 日志 ============
    void log(const std::string& level, const std::string& message);
    void logDebug(const std::string& msg) { log("DEBUG", msg); }
    void logInfo(const std::string& msg) { log("INFO", msg); }
    void logWarn(const std::string& msg) { log("WARN", msg); }
    void logError(const std::string& msg) { log("ERROR", msg); }
};

} // namespace ota
