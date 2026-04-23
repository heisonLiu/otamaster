#include "include/core/policy_engine.h"
#include "include/core/ota_context.h"

namespace ota {

// ==================== DefaultPolicyEngine 实现 ====================

bool DefaultPolicyEngine::isDownloadAllowed(const OtaContext& ctx) const {
    // 检查任务有效性
    if (ctx.isTaskExpired()) {
        return false;
    }
    if (ctx.isTaskCancelledByCloud()) {
        return false;
    }
    
    // 检查已有的重试次数
    if (ctx.getDownloadRetryCount() >= max_download_retry) {
        return false;
    }
    
    return true;
}

bool DefaultPolicyEngine::canRetryDownload(const OtaContext& ctx, int retry_limit) const {
    return ctx.getDownloadRetryCount() < retry_limit;
}

bool DefaultPolicyEngine::isVerifyAllowed(const OtaContext& ctx) const {
    // 校验不依赖外部状态，主要检查任务有效性
    if (ctx.isTaskExpired()) {
        return false;
    }
    if (ctx.isTaskCancelledByCloud()) {
        return false;
    }
    
    return true;
}

bool DefaultPolicyEngine::canRetryVerify(const OtaContext& ctx, int retry_limit) const {
    return ctx.getVerifyRetryCount() < retry_limit;
}

bool DefaultPolicyEngine::isInstallAllowed(const OtaContext& ctx) const {
    // 安装需要检查任务有效性
    if (ctx.isTaskExpired()) {
        return false;
    }
    if (ctx.isTaskCancelledByCloud()) {
        return false;
    }
    
    // 检查已有的重试次数
    if (ctx.getInstallRetryCount() >= max_install_retry) {
        return false;
    }
    
    return true;
}

bool DefaultPolicyEngine::canRetryInstall(const OtaContext& ctx, int retry_limit) const {
    return ctx.getInstallRetryCount() < retry_limit;
}

bool DefaultPolicyEngine::isTaskValid(const OtaContext& ctx) const {
    // 综合检查任务有效性
    if (ctx.isTaskExpired()) {
        return false;
    }
    if (ctx.isTaskCancelledByCloud()) {
        return false;
    }
    
    return true;
}

bool DefaultPolicyEngine::canResumeTask(const OtaContext& ctx) const {
    // 可以恢复的条件：
    // 1. 任务仍然有效
    // 2. 还有重试次数
    
    if (!isTaskValid(ctx)) {
        return false;
    }
    
    // 根据暂停前的状态判断
    OtaMainState prev_state = ctx.getPreviousMainState();
    
    if (prev_state == OtaMainState::DOWNLOADING && ctx.canResumeDownload()) {
        return ctx.getDownloadRetryCount() < max_download_retry;
    }
    
    if (prev_state == OtaMainState::INSTALLING && ctx.canResumeInstall()) {
        return ctx.getInstallRetryCount() < max_install_retry;
    }
    
    return false;
}

bool DefaultPolicyEngine::shouldPendDownloadConfirm(const OtaContext& ctx) const {
    // 如果超时次数达到限制，不应该再等待
    if (ctx.getDownloadConfirmTimeoutCount() >= max_download_confirm_timeout) {
        return false;
    }
    
    return true;
}

bool DefaultPolicyEngine::shouldPendInstallConfirm(const OtaContext& ctx) const {
    // 如果超时次数达到限制，不应该再等待
    if (ctx.getInstallConfirmTimeoutCount() >= max_install_confirm_timeout) {
        return false;
    }
    
    return true;
}

bool DefaultPolicyEngine::canResume(const OtaContext& ctx) const {
    return canResumeTask(ctx);
}

} // namespace ota
