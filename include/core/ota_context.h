#pragma once

#include <memory>
#include <string>
#include <vector>
#include <queue>
#include <functional>
#include "../common/types.h"
#include "../common/events.h"
#include "../common/constants.h"
#include "../enums/error_code.h"
#include "../models/task.h"
#include "event_bus.h"
#include "policy_engine.h"
#include "condition_engine.h"

namespace ota::utils {
    class StorageManager;
}

namespace ota {

// 前置声明
class IState;
class StateMachine;
class UpgradeStrategy;
class DownloadPolicy;
class InstallPolicy;
class DisplayPolicy;
class ProtocolManager;
class ReportService;
class EventBus;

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
    
    // Phase 2: 协议和上报
    std::shared_ptr<ProtocolManager> protocol_manager;
    std::shared_ptr<ReportService> report_service;
    
    // Phase 3: 事件驱动和持久化
    std::shared_ptr<EventBus> event_bus;
    std::shared_ptr<ota::utils::StorageManager> storage_manager;
    
    // 规则引擎（Context统一持有，State通过 get* 访问）
    std::shared_ptr<IPolicyEngine> policy_engine_;
    std::shared_ptr<IConditionEngine> condition_engine_;
    
    // Phase 4: 事件队列（避免递归和栈溢出）
    std::queue<Event> event_queue;
    int event_dispatch_count_;             // 每次run()内事件计数（风暴防护）
    
    // Phase 4: 暂停恢复管理
    StateType paused_from_state;           // 暂停前的状态（用于恢复）
    
    // 状态变化回调（用于自动上报、HMI通知等）
    using StateChangedCallback = std::function<void(StateType from, StateType to)>;
    StateChangedCallback on_state_changed_cb_;
    
    // ==================== Phase 4: 两层架构字段 ====================
    // MainState + SubState 两层状态跟踪
    OtaMainState main_state;               // 12个主要状态
    OtaSubState sub_state;                 // 细节状态
    OtaMainState previous_main_state_before_pause;  // 暂停前的主状态
    OtaSubState previous_sub_state_before_pause;    // 暂停前的子状态
    PauseReason pause_reason;              // 暂停原因
    
    // 任务标识
    int64_t task_id;                       // 云端任务ID
    int64_t strategy_id_;                  // 云端策略ID（上报时使用）
    int upgrade_mode_;                     // 升级模式（1=普通, 2=静默下载/普通安装, 3=全静默）
    std::string baseline_version_;         // 当前基线版本（上报时使用）
    
    // 重试计数（每个阶段独立）
    int download_retry_count;              // 下载重试次数
    int verify_retry_count;                // 校验重试次数
    int install_retry_count;               // 安装重试次数
    
    // 超时计数
    int download_confirm_timeout_count;    // 下载确认超时次数
    int install_confirm_timeout_count;     // 安装确认超时次数
    
    // 待确认标志
    bool pending_download_confirm;         // 待用户确认下载
    bool pending_install_confirm;          // 待用户确认安装
    
    // 恢复能力标志
    bool can_resume_download;              // 能否恢复下载
    bool can_resume_install;               // 能否恢复安装
    bool can_resume_transfer;              // 能否恢复传输
    
    // 任务有效性标志
    bool task_expired;                     // 任务是否过期
    bool task_cancelled_by_cloud;          // 云端是否取消
    bool task_force_upgrade;               // 是否强制升级
    
    // 最终结果
    FinalResult final_result;              // 升级最终结果
    std::string final_error_code;          // 最终错误码
    std::string final_error_desc;          // 最终错误描述
    
public:
    explicit OtaContext(const StateMachine& sm);
    ~OtaContext() = default;
    
    // ============ 状态转移 ============
    // 事件队列模式（异步驱动方式）
    void postEvent(Event event);           // 将事件入队
    void processEventQueue();              // 处理整个事件队列（内部使用）
    bool hasQueuedEvents() const { return !event_queue.empty(); }
    // Peek at the next queued event without consuming it (for mid-action interrupt checks)
    Event peekNextEvent() const { return event_queue.front(); }
    
    // 主驱动入口：封装事件循环，外部代码调用此方法
    // max_events: 单次 run() 最大处理事件数（防事件风暴）
    void run(int max_events = 200);
    
    // 注册状态变化回调（ReportService / HMI 通知等）
    void setOnStateChanged(StateChangedCallback cb) { on_state_changed_cb_ = std::move(cb); }
    
    // 内部状态转移方法
    void changeState(std::unique_ptr<IState> new_state);
    void transitionTo(Event event);
    
    // ============ 状态查询 ============
    IState* getCurrentState() const { return current_state.get(); }
    StateType getCurrentStateType() const { return current_type; }
    const StateMachine& getStateMachine() const { return state_machine; }
    std::string getCurrentStateName() const;
    
    // ============ 状态恢复 (Phase 3) ============
    void setCurrentState(StateType state_type);
    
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
    
    // ============ 协议管理 (Phase 2) ============
    void setProtocolManager(std::shared_ptr<ProtocolManager> pm) { protocol_manager = pm; }
    std::shared_ptr<ProtocolManager> getProtocolManager() const { return protocol_manager; }
    
    void setReportService(std::shared_ptr<ReportService> rs) { report_service = rs; }
    std::shared_ptr<ReportService> getReportService() const { return report_service; }
    
    // ============ 事件总线和存储 (Phase 3) ============
    void setEventBus(std::shared_ptr<EventBus> eb) { event_bus = eb; }
    std::shared_ptr<EventBus> getEventBus() const { return event_bus; }
    
    void setStorageManager(std::shared_ptr<ota::utils::StorageManager> sm) { storage_manager = sm; }
    std::shared_ptr<ota::utils::StorageManager> getStorageManager() const { return storage_manager; }
    
    // ============ 规则引擎 ============
    std::shared_ptr<IPolicyEngine> getPolicyEngine() const { return policy_engine_; }
    void setPolicyEngine(std::shared_ptr<IPolicyEngine> pe) { policy_engine_ = std::move(pe); }
    
    std::shared_ptr<IConditionEngine> getConditionEngine() const { return condition_engine_; }
    void setConditionEngine(std::shared_ptr<IConditionEngine> ce) { condition_engine_ = std::move(ce); }
    
    // ============ 暂停恢复管理 (Phase 4) ============
    void setPausedFromState(StateType state) { paused_from_state = state; }
    StateType getPausedFromState() const { return paused_from_state; }
    
    // ============ 两层架构管理 (Phase 4: 新增) ============
    // MainState 管理
    void setMainState(OtaMainState state) { main_state = state; }
    OtaMainState getMainState() const { return main_state; }
    
    // SubState 管理
    void setSubState(OtaSubState state) { sub_state = state; }
    OtaSubState getSubState() const { return sub_state; }
    
    // 暂停前状态保存
    void savePauseState(OtaMainState main, OtaSubState sub, PauseReason reason) {
        previous_main_state_before_pause = main;
        previous_sub_state_before_pause = sub;
        pause_reason = reason;
    }
    OtaMainState getPreviousMainState() const { return previous_main_state_before_pause; }
    OtaSubState getPreviousSubState() const { return previous_sub_state_before_pause; }
    PauseReason getPauseReason() const { return pause_reason; }
    
    // 任务ID
    void setTaskId(int64_t id) { task_id = id; }
    int64_t getTaskId() const { return task_id; }

    // 策略ID
    void setStrategyId(int64_t id) { strategy_id_ = id; }
    int64_t getStrategyId() const { return strategy_id_; }

    // 升级模式
    void setUpgradeMode(int mode) { upgrade_mode_ = mode; }
    int getUpgradeMode() const { return upgrade_mode_; }

    // 基线版本
    void setBaselineVersion(const std::string& v) { baseline_version_ = v; }
    const std::string& getBaselineVersion() const { return baseline_version_; }

    // 上下文清理（DONE/CANCELLED 后调用，为下次升级重置状态）
    void cleanupContext();
    
    // 重试计数管理
    int getDownloadRetryCount() const { return download_retry_count; }
    void incDownloadRetryCount() { download_retry_count++; }
    void resetDownloadRetryCount() { download_retry_count = 0; }
    
    int getVerifyRetryCount() const { return verify_retry_count; }
    void incVerifyRetryCount() { verify_retry_count++; }
    void resetVerifyRetryCount() { verify_retry_count = 0; }
    
    int getInstallRetryCount() const { return install_retry_count; }
    void incInstallRetryCount() { install_retry_count++; }
    void resetInstallRetryCount() { install_retry_count = 0; }
    
    // 超时计数管理
    int getDownloadConfirmTimeoutCount() const { return download_confirm_timeout_count; }
    void incDownloadConfirmTimeoutCount() { download_confirm_timeout_count++; }
    void resetDownloadConfirmTimeoutCount() { download_confirm_timeout_count = 0; }
    
    int getInstallConfirmTimeoutCount() const { return install_confirm_timeout_count; }
    void incInstallConfirmTimeoutCount() { install_confirm_timeout_count++; }
    void resetInstallConfirmTimeoutCount() { install_confirm_timeout_count = 0; }
    
    // 待确认标志
    void setPendingDownloadConfirm(bool pending) { pending_download_confirm = pending; }
    bool isPendingDownloadConfirm() const { return pending_download_confirm; }
    
    void setPendingInstallConfirm(bool pending) { pending_install_confirm = pending; }
    bool isPendingInstallConfirm() const { return pending_install_confirm; }
    
    // 恢复能力
    void setCanResumeDownload(bool can) { can_resume_download = can; }
    bool canResumeDownload() const { return can_resume_download; }
    
    void setCanResumeInstall(bool can) { can_resume_install = can; }
    bool canResumeInstall() const { return can_resume_install; }
    
    void setCanResumeTransfer(bool can) { can_resume_transfer = can; }
    bool canResumeTransfer() const { return can_resume_transfer; }
    
    // 任务有效性
    void setTaskExpired(bool expired) { task_expired = expired; }
    bool isTaskExpired() const { return task_expired; }
    
    void setTaskCancelledByCloud(bool cancelled) { task_cancelled_by_cloud = cancelled; }
    bool isTaskCancelledByCloud() const { return task_cancelled_by_cloud; }
    
    void setTaskForceUpgrade(bool force) { task_force_upgrade = force; }
    bool isTaskForceUpgrade() const { return task_force_upgrade; }
    
    // 最终结果
    void setFinalResult(FinalResult result) { final_result = result; }
    FinalResult getFinalResult() const { return final_result; }
    
    void setFinalError(const std::string& code, const std::string& desc) {
        final_error_code = code;
        final_error_desc = desc;
    }
    const std::string& getFinalErrorCode() const { return final_error_code; }
    const std::string& getFinalErrorDesc() const { return final_error_desc; }
    
    // ============ 日志 ============
    void log(const std::string& level, const std::string& message);
    void logDebug(const std::string& msg) { log("DEBUG", msg); }
    void logInfo(const std::string& msg) { log("INFO", msg); }
    void logWarn(const std::string& msg) { log("WARN", msg); }
    void logError(const std::string& msg) { log("ERROR", msg); }
};

} // namespace ota
