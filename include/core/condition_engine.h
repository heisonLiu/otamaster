#pragma once

#include <memory>
#include <functional>
#include <map>
#include <vector>
#include <string>

namespace ota {

// 前置声明
class OtaContext;

// ==================== 条件类型枚举 ====================
enum class ConditionType {
    // 车辆条件
    VEHICLE_SPEED = 0,                 // 车速
    GEAR_POSITION = 1,                 // 档位
    PARKING_STATUS = 2,                // 泊车状态
    IGNITION_STATUS = 3,               // 点火状态
    
    // 电池条件
    SOC_LEVEL = 10,                    // 电量百分比
    HIGH_VOLTAGE_STATUS = 11,          // 高压状态
    LOW_BATTERY = 12,                  // 低电量
    
    // 网络条件
    NETWORK_AVAILABLE = 20,            // 网络可用
    WIFI_AVAILABLE = 21,               // WiFi可用
    CELLULAR_AVAILABLE = 22,           // 移动网络可用
    
    // 时间条件
    SCHEDULED_TIME_MET = 30,           // 预约时间到达
    OFF_PEAK_HOURS = 31,               // 非高峰时段
    
    // 存储条件
    SUFFICIENT_STORAGE = 40,           // 存储空间充足
    
    // 其他
    NO_ACTIVE_CALL = 50,               // 无活跃通话
};

inline const char* conditionTypeToString(ConditionType type) {
    switch(type) {
        case ConditionType::VEHICLE_SPEED:         return "VEHICLE_SPEED";
        case ConditionType::GEAR_POSITION:         return "GEAR_POSITION";
        case ConditionType::PARKING_STATUS:        return "PARKING_STATUS";
        case ConditionType::IGNITION_STATUS:       return "IGNITION_STATUS";
        case ConditionType::SOC_LEVEL:             return "SOC_LEVEL";
        case ConditionType::HIGH_VOLTAGE_STATUS:   return "HIGH_VOLTAGE_STATUS";
        case ConditionType::LOW_BATTERY:           return "LOW_BATTERY";
        case ConditionType::NETWORK_AVAILABLE:     return "NETWORK_AVAILABLE";
        case ConditionType::WIFI_AVAILABLE:        return "WIFI_AVAILABLE";
        case ConditionType::CELLULAR_AVAILABLE:    return "CELLULAR_AVAILABLE";
        case ConditionType::SCHEDULED_TIME_MET:    return "SCHEDULED_TIME_MET";
        case ConditionType::OFF_PEAK_HOURS:        return "OFF_PEAK_HOURS";
        case ConditionType::SUFFICIENT_STORAGE:    return "SUFFICIENT_STORAGE";
        case ConditionType::NO_ACTIVE_CALL:        return "NO_ACTIVE_CALL";
        default:                                   return "UNKNOWN_CONDITION";
    }
}

// ==================== 条件组 ====================
struct ConditionGroup {
    std::vector<ConditionType> required_conditions;  // 必需条件
    std::string name;                               // 组名称
    
    ConditionGroup() = default;
    ConditionGroup(const std::string& n) : name(n) {}
};

// ==================== ConditionEngine 接口 ====================
// 职责：判断"条件是否满足"
// 例如：网络是否可用？车速是否合适？电量是否充足？
class IConditionEngine {
public:
    virtual ~IConditionEngine() = default;
    
    // 注册条件检查器
    using ConditionChecker = std::function<bool()>;
    virtual void registerChecker(ConditionType type, ConditionChecker checker) = 0;
    
    // 评估条件组
    virtual bool evaluate(const ConditionGroup& group) const = 0;
    virtual std::vector<ConditionType> getFailedConditions(const ConditionGroup& group) const = 0;
    
    // 单个条件检查
    virtual bool checkCondition(ConditionType type) const = 0;
};

// ==================== 默认 ConditionEngine 实现 ====================
class DefaultConditionEngine : public IConditionEngine {
private:
    std::map<ConditionType, ConditionChecker> checkers;
    
public:
    DefaultConditionEngine();
    
    void registerChecker(ConditionType type, ConditionChecker checker) override;
    bool evaluate(const ConditionGroup& group) const override;
    std::vector<ConditionType> getFailedConditions(const ConditionGroup& group) const override;
    bool checkCondition(ConditionType type) const override;
};

// ==================== 条件构建器（Helper 函数） ====================

// 下载前的条件组
inline ConditionGroup buildPreDownloadConditions() {
    ConditionGroup group("PRE_DOWNLOAD");
    group.required_conditions = {
        ConditionType::NETWORK_AVAILABLE,      // 必须有网络
        ConditionType::SUFFICIENT_STORAGE,     // 必须有足够存储
        // 可选：ConditionType::VEHICLE_SPEED (高速不下载)
    };
    return group;
}

// 安装前的条件组
inline ConditionGroup buildPreInstallConditions() {
    ConditionGroup group("PRE_INSTALL");
    group.required_conditions = {
        ConditionType::IGNITION_STATUS,        // 必须点火
        ConditionType::PARKING_STATUS,         // 必须泊车
        ConditionType::SOC_LEVEL,              // 电量充足
        ConditionType::VEHICLE_SPEED,          // 车速为0
        ConditionType::NO_ACTIVE_CALL,         // 无活跃通话
    };
    return group;
}

// 恢复下载的条件组
inline ConditionGroup buildResumeDownloadConditions() {
    ConditionGroup group("RESUME_DOWNLOAD");
    group.required_conditions = {
        ConditionType::NETWORK_AVAILABLE,
        ConditionType::SUFFICIENT_STORAGE,
    };
    return group;
}

// 恢复安装的条件组
inline ConditionGroup buildResumeInstallConditions() {
    ConditionGroup group("RESUME_INSTALL");
    group.required_conditions = {
        ConditionType::IGNITION_STATUS,
        ConditionType::PARKING_STATUS,
        ConditionType::SOC_LEVEL,
    };
    return group;
}

} // namespace ota
