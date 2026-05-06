#pragma once

#include <memory>
#include <string>

namespace ota {

// 前置声明
class OtaContext;

// ==================== PolicyEngine 接口 ====================
// 职责：决定"能不能做"这个操作
// 例如：能否开始下载？能否重试？能否恢复？
class IPolicyEngine {
public:
    virtual ~IPolicyEngine() = default;
    
    // 下载相关
    virtual bool isDownloadAllowed(const OtaContext& ctx) const = 0;
    virtual bool canRetryDownload(const OtaContext& ctx, int retry_limit) const = 0;
    
    // 校验相关
    virtual bool isVerifyAllowed(const OtaContext& ctx) const = 0;
    virtual bool canRetryVerify(const OtaContext& ctx, int retry_limit) const = 0;
    
    // 安装相关
    virtual bool isInstallAllowed(const OtaContext& ctx) const = 0;
    virtual bool canRetryInstall(const OtaContext& ctx, int retry_limit) const = 0;
    
    // 任务管理
    virtual bool isTaskValid(const OtaContext& ctx) const = 0;
    virtual bool canResumeTask(const OtaContext& ctx) const = 0;
    
    // 确认超时处理
    virtual bool shouldPendDownloadConfirm(const OtaContext& ctx) const = 0;
    virtual bool shouldPendInstallConfirm(const OtaContext& ctx) const = 0;
    
    // 暂停恢复
    virtual bool canResume(const OtaContext& ctx) const = 0;
    
    // 重试上限查询（供 State 无需强转即可获取配置值）
    virtual int getMaxDownloadRetry() const = 0;
    virtual int getMaxVerifyRetry() const = 0;
    virtual int getMaxInstallRetry() const = 0;
};

// ==================== 默认 PolicyEngine 实现 ====================
class DefaultPolicyEngine : public IPolicyEngine {
public:
    // 配置参数
    int max_download_retry = 3;
    int max_verify_retry = 2;
    int max_install_retry = 2;
    int max_download_confirm_timeout = 2;
    int max_install_confirm_timeout = 2;
    int download_package_size_limit = 2000;  // MB
    
    // 实现接口
    bool isDownloadAllowed(const OtaContext& ctx) const override;
    bool canRetryDownload(const OtaContext& ctx, int retry_limit) const override;
    
    bool isVerifyAllowed(const OtaContext& ctx) const override;
    bool canRetryVerify(const OtaContext& ctx, int retry_limit) const override;
    
    bool isInstallAllowed(const OtaContext& ctx) const override;
    bool canRetryInstall(const OtaContext& ctx, int retry_limit) const override;
    
    bool isTaskValid(const OtaContext& ctx) const override;
    bool canResumeTask(const OtaContext& ctx) const override;
    
    bool shouldPendDownloadConfirm(const OtaContext& ctx) const override;
    bool shouldPendInstallConfirm(const OtaContext& ctx) const override;
    
    bool canResume(const OtaContext& ctx) const override;
    
    int getMaxDownloadRetry() const override { return max_download_retry; }
    int getMaxVerifyRetry() const override { return max_verify_retry; }
    int getMaxInstallRetry() const override { return max_install_retry; }
};

} // namespace ota
