#include "../include/core/state_machine.h"
#include "../include/states/idle_state.h"
#include "../include/states/checking_state.h"
#include "../include/states/downloading_state.h"
#include "../include/states/verifying_state.h"
#include "../include/states/installing_state.h"
#include "../include/states/done_state.h"
#include "../include/states/error_state.h"
#include "../include/states/rollback_state.h"
#include <iostream>
#include <chrono>
#include <iomanip>

namespace ota {

// ==================== StateMachine ====================
std::unique_ptr<IState> StateMachine::createState(StateType type) const {
    switch (type) {
        case StateType::IDLE:
            return std::make_unique<IdleState>();
        case StateType::CHECKING:
            return std::make_unique<CheckingState>();
        case StateType::DOWNLOADING:
            return std::make_unique<DownloadingState>();
        case StateType::VERIFYING:
            return std::make_unique<VerifyingState>();
        case StateType::INSTALLING:
            return std::make_unique<InstallingState>();
        case StateType::DONE:
            return std::make_unique<DoneState>();
        case StateType::ERROR:
            return std::make_unique<ErrorState>();
        case StateType::ROLLBACK:
            return std::make_unique<RollbackState>();
        default:
            return std::make_unique<IdleState>();
    }
}

// ==================== OtaContext ====================
OtaContext::OtaContext(const StateMachine& sm)
    : state_machine(sm), current_type(StateType::IDLE) {
    // 初始化为IDLE状态（稍后在changeState中实现具体状态）
}

OtaContext::~OtaContext() = default;

void OtaContext::changeState(std::unique_ptr<IState> new_state) {
    // 退出旧状态
    if (current_state) {
        current_state->onExit(*this);
    }
    
    // 切换到新状态
    current_state = std::move(new_state);
    current_type = current_state->type();
    
    // 进入新状态
    log("Entering state: " + current_state->name());
    current_state->onEntry(*this);
    
    // 执行状态动作
    current_state->do_action(*this);
}

void OtaContext::postEvent(Event event) {
    if (!current_state) {
        log("ERROR: No current state!");
        return;
    }
    
    log("Posting event: " + std::to_string(static_cast<int>(event)));
    current_state->handleEvent(*this, event);
}

void OtaContext::transitionTo(Event event) {
    StateType next_state = state_machine.getNext(current_type, event);
    if (next_state != current_type) {
        auto new_state = state_machine.createState(next_state);
        changeState(std::move(new_state));
    } else {
        log("WARNING: No transition defined for this event");
    }
}

void OtaContext::log(const std::string& message) const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto tm = std::localtime(&time);
    
    std::cout << "[" << std::put_time(tm, "%H:%M:%S") << "] "
              << "[" << (current_state ? current_state->name() : "UNKNOWN") << "] "
              << message << std::endl;
}

} // namespace ota
