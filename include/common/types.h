#ifndef OTA_COMMON_TYPES_H
#define OTA_COMMON_TYPES_H

#include <string>
#include <cstdint>

namespace ota {

// ==================== 基础类型定义 ====================

// StateType: OTA系统状态
enum class StateType {
    IDLE,              // 空闲
    CHECKING,          // 前置检查
    DOWNLOADING,       // 下载中
    VERIFYING,         // 校验中
    INSTALLING,        // 升级中
    DONE,              // 完成
    ERROR,             // 错误
    ROLLBACK,          // 回滚
};

// ECU标识
struct ECUId {
    std::string node_id;    // ECU节点ID（如 "TCU", "MCU"）
    uint8_t address;        // ECU地址
    std::string version;    // 当前版本

    ECUId() = default;
    ECUId(const std::string& id, uint8_t addr, const std::string& ver)
        : node_id(id), address(addr), version(ver) {}
};

// 升级策略类型（enum）
enum class UpgradeStrategyType {
    SILENT,             // 静默升级
    MANDATORY,          // 强制升级
    SCHEDULED,          // 预约升级
};

// 前置条件检查结果
struct PreconditionCheckResult {
    bool passed;
    std::string reason;
    uint32_t error_code;

    PreconditionCheckResult() : passed(true), error_code(0) {}
};

} // namespace ota

#endif // OTA_COMMON_TYPES_H
