// ==================== OTA上下文实现 ====================
// 职责：核心状态生命周期管理，实现事件转移
// 流程：onExit → state_swap → onEntry → do_action
// 日志：记录每个生命周期转移、错误、进度等

#include "include/core/ota_context.h"
#include "include/core/state_machine.h"
#include "include/models/task.h"
#include "include/utils/logger.h"
#include "include/utils/time_util.h"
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
      current_phase_start_time(0) {
    
    current_state = state_machine.createState(StateType::IDLE);
    logInfo("[OtaContext::constructor] OTA context initialized with IDLE state");
}

void OtaContext::changeState(std::unique_ptr<IState> new_state) {
    if (!new_state) {
        logError("[OtaContext::changeState] Cannot change to null state");
        return;
    }
    
    StateType new_type = new_state->type();
    
    // onExit
    if (current_state) {
        logDebug("[OtaContext::changeState] Calling onExit for state: " + current_state->name());
        current_state->onExit(*this);
    }
    
    // Change state
    current_state = std::move(new_state);
    current_type = new_type;
    logInfo("[OtaContext::changeState] State changed to: " + current_state->name());
    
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
    if (current_state) {
        current_state->handleEvent(*this, event);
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

} // namespace ota
