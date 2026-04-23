#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace ota {

// 资源项
struct Resource {
    std::string key;   // ecuSwVersion 等
    std::string value; // 版本值
};

// 条件表达式（描述具体信号判断逻辑，来自云端条件规则）
struct Expression {
    int operator_type = 3;  // 1 >, 2 >=, 3 ==, 4 !=, 5 <, 6 <=
    int data_type = 2;       // 1=uint8, 2=uint32, 3=int32, 4=uint64, 5=float, 6=string
    int data_length = 4;
    std::string value;
    int relation_type = 1;   // 1=and, 2=or（与下一个表达式的连接关系）
};

// 依赖ECU项
struct DependenceEcuItem {
    int type;  // 1=升级前依赖, 2=升级后依赖
    std::string ecu_request_id;
    std::string ecu_sw_module_id;
    std::vector<Resource> resources;
};

// ECU分组成员
struct EcuGroupMember {
    std::string ecu_request_id;
    std::string ecu_sw_module_id;
    std::string upgrade_priority;    // 升级优先级 格式：0xABCDEF
    int active_priority = 0;         // 激活顺序
    int is_pre_install_required = 0; // 是否支持预安装
    int upgrade_estimated_seconds = 0;  // 预计耗时
    int upgrade_timeout_seconds = 0;    // 超时时间
};

// ECU分组规则
struct EcuGroupRule {
    int group_id;
    int on_failure_action;           // 1=回滚, 2=停止, 3=继续
    int group_rollback_retry_count;
    std::vector<EcuGroupMember> group_ecus;
};

// 条件规则（前置条件，含完整表达式集合）
struct ConditionRule {
    std::string source_code;  // CAN数据来源
    std::string signal_id;    // 消息索引
    std::string signal_name;  // 消息名称
    std::vector<Expression> expressions;  // 条件表达式集合（描述具体判断逻辑）
    int relation_type = 1;    // 表达式连接：1=and, 2=or
};

// 安装前置条件组（协议层，来自云端 API 响应，区别于 condition_engine.h 的本地检查组）
struct InstallConditionGroup {
    int mode;  // 升级模式
    std::vector<ConditionRule> rules;
};

// 安装策略
class InstallPolicy {
public:
    InstallPolicy() = default;
    ~InstallPolicy() = default;

    // 安装重试次数
    int getInstallRetryCount() const { return install_retry_count_; }
    void setInstallRetryCount(int count) { install_retry_count_ = count; }

    // 回滚重试次数
    int getRollbackRetryCount() const { return rollback_retry_count_; }
    void setRollbackRetryCount(int count) { rollback_retry_count_ = count; }

    // 总预计耗时（秒）
    int getTotalEstimatedSeconds() const { return total_estimated_seconds_; }
    void setTotalEstimatedSeconds(int seconds) { total_estimated_seconds_ = seconds; }

    // 静默安装时间窗口（秒级 Unix 时间戳，0 表示不限制）
    int64_t getAutoInstallStartTime() const { return auto_install_start_time_; }
    void setAutoInstallStartTime(int64_t t) { auto_install_start_time_ = t; }

    int64_t getAutoInstallEndTime() const { return auto_install_end_time_; }
    void setAutoInstallEndTime(int64_t t) { auto_install_end_time_ = t; }

    int64_t getRecommendInstallTime() const { return recommend_install_time_; }
    void setRecommendInstallTime(int64_t t) { recommend_install_time_ = t; }

    // 安装前置条件列表
    const std::vector<InstallConditionGroup>& getInstallPreconditions() const { return install_preconditions_; }
    void addInstallPrecondition(const InstallConditionGroup& cond) { install_preconditions_.push_back(cond); }

    // 依赖ECU列表
    const std::vector<DependenceEcuItem>& getDependenceEcuList() const { return dependence_ecu_list_; }
    void addDependenceEcuItem(const DependenceEcuItem& item) { dependence_ecu_list_.push_back(item); }

    // ECU分组规则列表
    const std::vector<EcuGroupRule>& getEcuGroupRules() const { return ecu_group_rules_; }
    void addEcuGroupRule(const EcuGroupRule& rule) { ecu_group_rules_.push_back(rule); }

private:
    int install_retry_count_ = 3;
    int rollback_retry_count_ = 1;
    int total_estimated_seconds_ = 600;
    int64_t auto_install_start_time_ = 0;   // 静默安装开始时间（0=不限）
    int64_t auto_install_end_time_ = 0;     // 静默安装结束时间（0=不限）
    int64_t recommend_install_time_ = 0;    // 推荐安装时间（0=不限）
    std::vector<InstallConditionGroup> install_preconditions_;
    std::vector<DependenceEcuItem> dependence_ecu_list_;
    std::vector<EcuGroupRule> ecu_group_rules_;
};

} // namespace ota
