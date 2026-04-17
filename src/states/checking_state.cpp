#include "states/checking_state.h"
#include "core/state_machine.h"
#include "core/config.h"

namespace ota {

void CheckingState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Initializing precondition checks...");
}

void CheckingState::do_action(OtaContext& ctx) {
    ctx.log("  [Check] Reading vehicle status...");
    
    // 从全局配置读取预检查参数（由云端下发）
    const auto& cfg = OtaConfig::getInstance().precheck;
    
    // 模拟从车辆总线读取的数据
    int battery = 85;       // TODO: 从CAN总线读取
    int speed = 0;          // TODO: 从CAN总线读取
    char gear = 'P';        // TODO: 从CAN总线读取
    
    // 按照云端配置执行检查
    bool battery_ok = (battery >= cfg.min_battery_percent);
    bool speed_ok = (speed <= cfg.max_vehicle_speed);
    bool gear_ok = (gear == cfg.required_gear);
    
    // 记录检查过程
    ctx.log("  [Check] Battery: " + std::to_string(battery) + "% (min required: " + std::to_string(cfg.min_battery_percent) + "%)");
    ctx.log("  [Check] Vehicle Speed: " + std::to_string(speed) + " km/h (max allowed: " + std::to_string(cfg.max_vehicle_speed) + ")");
    ctx.log("  [Check] Gear: " + std::string(1, gear) + " (required: " + std::string(1, cfg.required_gear) + ")");
    
    // 所有检查必须通过
    if (battery_ok && speed_ok && gear_ok) {
        ctx.postEvent(Event::PRECHECK_SUCCESS);
    } else {
        ctx.postEvent(Event::PRECHECK_FAIL);
    }
}

void CheckingState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::PRECHECK_SUCCESS) {
        ctx.log("  [Transition] Checks passed, transitioning to DOWNLOADING");
        ctx.transitionTo(event);
    } else if (event == Event::PRECHECK_FAIL) {
        ctx.log("  [Transition] Checks failed, transitioning to IDLE");
        ctx.transitionTo(event);
    }
}

void CheckingState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving CHECKING state");
}

} // namespace ota


