#include "include/core/condition_engine.h"
#include "include/core/ota_context.h"

namespace ota {

// ==================== DefaultConditionEngine 实现 ====================

DefaultConditionEngine::DefaultConditionEngine() {
    // 注册默认检查器（都返回 true，表示条件满足）
    // 实际应用中，这些应该被来自车辆/系统的真实回调函数替代
    
    // 车辆条件
    registerChecker(ConditionType::VEHICLE_SPEED, []() { return true; });
    registerChecker(ConditionType::GEAR_POSITION, []() { return true; });
    registerChecker(ConditionType::PARKING_STATUS, []() { return true; });
    registerChecker(ConditionType::IGNITION_STATUS, []() { return true; });
    
    // 电池条件
    registerChecker(ConditionType::SOC_LEVEL, []() { return true; });
    registerChecker(ConditionType::HIGH_VOLTAGE_STATUS, []() { return true; });
    registerChecker(ConditionType::LOW_BATTERY, []() { return false; }); // 默认无低电量
    
    // 网络条件
    registerChecker(ConditionType::NETWORK_AVAILABLE, []() { return true; });
    registerChecker(ConditionType::WIFI_AVAILABLE, []() { return true; });
    registerChecker(ConditionType::CELLULAR_AVAILABLE, []() { return true; });
    
    // 时间条件
    registerChecker(ConditionType::SCHEDULED_TIME_MET, []() { return true; });
    registerChecker(ConditionType::OFF_PEAK_HOURS, []() { return true; });
    
    // 存储条件
    registerChecker(ConditionType::SUFFICIENT_STORAGE, []() { return true; });
    
    // 其他
    registerChecker(ConditionType::NO_ACTIVE_CALL, []() { return true; });
}

void DefaultConditionEngine::registerChecker(ConditionType type, ConditionChecker checker) {
    checkers[type] = checker;
}

bool DefaultConditionEngine::evaluate(const ConditionGroup& group) const {
    // 所有条件都必须满足
    for (ConditionType cond : group.required_conditions) {
        if (!checkCondition(cond)) {
            return false;
        }
    }
    return true;
}

std::vector<ConditionType> DefaultConditionEngine::getFailedConditions(const ConditionGroup& group) const {
    std::vector<ConditionType> failed;
    
    for (ConditionType cond : group.required_conditions) {
        if (!checkCondition(cond)) {
            failed.push_back(cond);
        }
    }
    
    return failed;
}

bool DefaultConditionEngine::checkCondition(ConditionType type) const {
    auto it = checkers.find(type);
    
    if (it == checkers.end()) {
        // 未注册的条件默认认为满足
        return true;
    }
    
    // 调用检查器回调
    return it->second();
}

} // namespace ota
