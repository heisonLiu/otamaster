// ==================== OTA上下文实现 ====================
// 职责：核心状态生命周期管理，实现事件转移
// 流程：onExit → state_swap → onEntry → do_action
// 日志：记录每个生命周期转移、错误、进度等

#include "include/core/ota_context.h"
#include "include/core/state_machine.h"
#include "include/core/policy_engine.h"
#include "include/core/condition_engine.h"
#include "include/models/task.h"
#include "include/utils/logger.h"
#include "include/utils/storage_manager.h"
#include "include/utils/time_util.h"
#include "include/protocol/protocol_manager.h"
#include <sstream>

namespace ota {

OtaContext::OtaContext(const StateMachine& sm) 
    : current_type(StateType::IDLE),
      state_machine(sm),
      overall_progress(0),
      download_progress(0),
      install_progress(0),
      last_error_code(ErrorCode::SUCCESS),
      retry_count(0),
      start_time(0),
      current_phase_start_time(0),
      // ==================== 两层架构字段初始化 ====================
      main_state(OtaMainState::IDLE),
      sub_state(OtaSubState::NONE),
      previous_main_state_before_pause(OtaMainState::IDLE),
      previous_sub_state_before_pause(OtaSubState::NONE),
      pause_reason(PauseReason::USER_REQUEST),
      paused_from_state(StateType::IDLE),
      task_id(0),
      strategy_id_(0),
      upgrade_mode_(0),
      baseline_version_(""),
      download_retry_count(0),
      verify_retry_count(0),
      install_retry_count(0),
      download_confirm_timeout_count(0),
      install_confirm_timeout_count(0),
      pending_download_confirm(false),
      pending_install_confirm(false),
      can_resume_download(false),
      can_resume_install(false),
      can_resume_transfer(false),
      task_expired(false),
      task_cancelled_by_cloud(false),
      task_force_upgrade(false),
      final_result(FinalResult::FAILED),
      event_dispatch_count_(0),
      policy_engine_(std::make_shared<DefaultPolicyEngine>()),
      condition_engine_(std::make_shared<DefaultConditionEngine>()) {
    
    current_state = state_machine.createState(StateType::IDLE);
    logInfo("[OtaContext::constructor] OTA context initialized with IDLE state");
}

void OtaContext::changeState(std::unique_ptr<IState> new_state) {
    if (!new_state) {
        logError("[OtaContext::changeState] Cannot change to null state");
        return;
    }
    
    StateType new_type = new_state->type();
    StateType old_type = current_type;    // 记录旧状态（回调用）
    
    // onExit
    if (current_state) {
        logDebug("[OtaContext::changeState] Calling onExit for state: " + current_state->name());
        current_state->onExit(*this);
    }
    
    // Change state
    current_state = std::move(new_state);
    current_type = new_type;
    logInfo("[OtaContext::changeState] State changed to: " + current_state->name());
    
    // 状态变化回调（ReportService、HMI等外部组件可在此时自动上报）
    if (on_state_changed_cb_) {
        on_state_changed_cb_(old_type, new_type);
    }
    
    // Phase 3: 保存状态到存储
    if (storage_manager) {
        ota::utils::OtaStateSnapshot snapshot;
        snapshot.current_state = new_type;
        snapshot.progress = overall_progress;
        snapshot.task_id = upgrade_task ? upgrade_task->task_id : "";
        snapshot.session_id = session_id;
        snapshot.device_id = protocol_manager ? protocol_manager->getDeviceId() : "";
        snapshot.timestamp = time(nullptr);
        
        storage_manager->saveState(snapshot);
    }
    
    // Call onEntry
    logDebug("[OtaContext::changeState] Calling onEntry for state: " + current_state->name());
    current_state->onEntry(*this);
    
    // Call do_action
    logDebug("[OtaContext::changeState] Calling do_action for state: " + current_state->name());
    current_state->do_action(*this);
}

void OtaContext::transitionTo(Event event) {
    StateType next_type = state_machine.getNext(current_type, event);
    
    if (next_type == current_type) {
        logWarn("[OtaContext::transitionTo] No transition defined for event in " + current_state->name());
        return;
    }
    
    auto new_state = state_machine.createState(next_type);
    changeState(std::move(new_state));
}

void OtaContext::postEvent(Event event) {
    logDebug("[OtaContext::postEvent] Event enqueued: " + std::string(eventToString(event)));
    event_queue.push(event);
}

void OtaContext::processEventQueue() {
    // 事件风暴防护：单次进入最多处理 50 个事件
    // 超出说明 State 里发生了无限循环或事件风暴
    const int MAX_EVENTS_PER_CALL = 50;
    int processed = 0;
    
    while (!event_queue.empty() && processed < MAX_EVENTS_PER_CALL) {
        Event event = event_queue.front();
        event_queue.pop();
        processed++;
        event_dispatch_count_++;
        
        logDebug("[OtaContext::processEventQueue] Processing event: " + std::string(eventToString(event)));
        
        // 超时时设置 pending 标志（转移到 IDLE，但保留待确认信息）
        if (event == Event::DOWNLOAD_CONFIRM_TIMEOUT) {
            logInfo("[OtaContext::processEventQueue] Setting pending_download_confirm=true on timeout");
            pending_download_confirm = true;
            download_confirm_timeout_count++;
        } else if (event == Event::INSTALL_CONFIRM_TIMEOUT) {
            logInfo("[OtaContext::processEventQueue] Setting pending_install_confirm=true on timeout");
            pending_install_confirm = true;
            install_confirm_timeout_count++;
        }
        
        StateType next_type = state_machine.getNext(current_type, event);
        
        if (next_type != current_type) {
            auto new_state = state_machine.createState(next_type);
            changeState(std::move(new_state));
        } else if (state_machine.hasTransition(current_type, event)) {
            // 显式自循环（如 DOWNLOADING + DOWNLOAD_PROGRESS → DOWNLOADING）
            // 不触发 onExit/onEntry，直接推进 do_action，控制权立即交还事件循环
            if (current_state) {
                logDebug("[OtaContext::processEventQueue] Self-transition for event " +
                         std::string(eventToString(event)) + " -> calling do_action");
                current_state->do_action(*this);
            }
        } else {
            // 查表未命中：目标状态是动态的（如 USER_RESUME 恢复到 paused_from_state）
            // 或该状态对此事件有自定义处理逻辑，交由 handleEvent 处理
            if (current_state) {
                logDebug("[OtaContext::processEventQueue] Dynamic/custom routing for event " +
                         std::string(eventToString(event)) + " in state " + current_state->name() +
                         " -> delegating to handleEvent");
                current_state->handleEvent(*this, event);
            }
        }
    }
    
    if (processed >= MAX_EVENTS_PER_CALL && !event_queue.empty()) {
        logWarn("[OtaContext::processEventQueue] WARNING: per-call event limit reached (" +
                std::to_string(MAX_EVENTS_PER_CALL) + "), check for event storms");
    }
}

void OtaContext::run(int max_events) {
    // 封装主事件循环，外部代码不再需要手写循环
    // 终止条件：队列为空（所有挂起事件处理完毕）
    event_dispatch_count_ = 0;
    
    while (!event_queue.empty()) {
        if (event_dispatch_count_ >= max_events) {
            logError("[OtaContext::run] Total event limit reached (" + std::to_string(max_events) +
                     "), force-stopping. Check for infinite loops in state machine");
            break;
        }
        processEventQueue();
    }
}

std::string OtaContext::getCurrentStateName() const {
    return current_state ? current_state->name() : "UNKNOWN";
}

void OtaContext::log(const std::string& level, const std::string& message) {
    std::stringstream ss;
    ss << "[" << getCurrentStateName() << "] " << message;
    
    if (level == "DEBUG") {
        utils::Logger::getInstance().debug(ss.str());
    } else if (level == "INFO") {
        utils::Logger::getInstance().info(ss.str());
    } else if (level == "WARN") {
        utils::Logger::getInstance().warn(ss.str());
    } else if (level == "ERROR") {
        utils::Logger::getInstance().error(ss.str());
    }
}

void OtaContext::setCurrentState(StateType state_type) {
    current_type = state_type;
    current_state = state_machine.createState(state_type);
}

void OtaContext::cleanupContext() {
    // 清理任务和会话数据，为下一次升级周期做准备
    upgrade_task.reset();
    session_id.clear();
    upgrade_strategy.reset();
    download_policy.reset();
    install_policy.reset();
    display_policy.reset();

    // 重置标识
    task_id = 0;
    strategy_id_ = 0;
    upgrade_mode_ = 0;
    baseline_version_.clear();

    // 重置进度
    overall_progress = 0;
    download_progress = 0;
    install_progress = 0;

    // 重置重试计数
    download_retry_count = 0;
    verify_retry_count = 0;
    install_retry_count = 0;

    // 重置超时计数
    download_confirm_timeout_count = 0;
    install_confirm_timeout_count = 0;

    // 重置标志
    pending_download_confirm = false;
    pending_install_confirm = false;
    task_expired = false;
    task_cancelled_by_cloud = false;

    // 重置错误
    last_error_code = ErrorCode::SUCCESS;
    last_error_message.clear();
    final_error_code.clear();
    final_error_desc.clear();

    logInfo("[OtaContext::cleanupContext] Context cleaned up, ready for next upgrade cycle");
}

} // namespace ota
