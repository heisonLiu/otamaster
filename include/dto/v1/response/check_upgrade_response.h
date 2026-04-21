#pragma once

#include <string>
#include <cstdint>
#include <memory>
#include "include/models/upgrade_strategy.h"
#include "include/models/download_policy.h"
#include "include/models/install_policy.h"
#include "include/models/display_policy.h"

namespace ota {

// 检测升级响应 DTO
class CheckUpgradeResponse {
public:
    CheckUpgradeResponse() = default;
    ~CheckUpgradeResponse() = default;

    // 响应状态码
    int getCode() const { return code_; }
    void setCode(int code) { code_ = code; }

    // 响应消息
    std::string getMsg() const { return msg_; }
    void setMsg(const std::string& msg) { msg_ = msg; }

    // 响应时间戳
    int64_t getTimestamp() const { return timestamp_; }
    void setTimestamp(int64_t ts) { timestamp_ = ts; }

    // ========== data 字段 ==========

    // 会话ID
    std::string getSessionId() const { return session_id_; }
    void setSessionId(const std::string& id) { session_id_ = id; }

    // 任务ID
    int64_t getTaskId() const { return task_id_; }
    void setTaskId(int64_t id) { task_id_ = id; }

    // 策略ID
    int64_t getStrategyId() const { return strategy_id_; }
    void setStrategyId(int64_t id) { strategy_id_ = id; }

    // 基线版本号
    std::string getBaselineVersion() const { return baseline_version_; }
    void setBaselineVersion(const std::string& v) { baseline_version_ = v; }

    // 升级模式
    int getUpgradeMode() const { return upgrade_mode_; }
    void setUpgradeMode(int mode) { upgrade_mode_ = mode; }

    // 升级策略
    UpgradeStrategy* getUpgradeStrategy() const { return upgrade_strategy_.get(); }
    void setUpgradeStrategy(std::shared_ptr<UpgradeStrategy> strategy) { upgrade_strategy_ = strategy; }

    // 显示策略
    DisplayPolicy* getDisplayPolicy() const { return display_policy_.get(); }
    void setDisplayPolicy(std::shared_ptr<DisplayPolicy> policy) { display_policy_ = policy; }

    // 下载策略
    DownloadPolicy* getDownloadPolicy() const { return download_policy_.get(); }
    void setDownloadPolicy(std::shared_ptr<DownloadPolicy> policy) { download_policy_ = policy; }

    // 安装策略
    InstallPolicy* getInstallPolicy() const { return install_policy_.get(); }
    void setInstallPolicy(std::shared_ptr<InstallPolicy> policy) { install_policy_ = policy; }

private:
    // 响应头
    int code_ = 0;
    std::string msg_;
    int64_t timestamp_ = 0;

    // 响应体中的 data
    std::string session_id_;
    int64_t task_id_ = 0;
    int64_t strategy_id_ = 0;
    std::string baseline_version_;
    int upgrade_mode_ = 0;

    // 嵌套对象
    std::shared_ptr<UpgradeStrategy> upgrade_strategy_ = std::make_shared<UpgradeStrategy>();
    std::shared_ptr<DisplayPolicy> display_policy_ = std::make_shared<DisplayPolicy>();
    std::shared_ptr<DownloadPolicy> download_policy_ = std::make_shared<DownloadPolicy>();
    std::shared_ptr<InstallPolicy> install_policy_ = std::make_shared<InstallPolicy>();
};

} // namespace ota
