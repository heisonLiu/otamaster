// ==================== 下载状态实现 ====================
// 职责：从云端或镜像服务器下载固件包，处理可恢复性失败的内部重试
// 流程：DOWNLOADING → (下载成功) → VERIFYING 或 (下载失败) → ERROR
// 日志：记录下载进度、文件大小、速度等
// 特殊：Retryable Fail在内部处理，不进入状态表

#include "include/states/downloading_state.h"
#include "include/core/ota_context.h"
#include "include/core/policy_engine.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"
#include "include/models/download_policy.h"

namespace ota {

void DownloadingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering DOWNLOADING state");
    ctx.setDownloadProgress(0);
    ctx.setSubState(OtaSubState::DOWNLOAD_IN_PROGRESS);
}

void DownloadingState::do_action(OtaContext& ctx) {
    ctx.logInfo("[DOWNLOADING::do_action] START - Using DownloadPolicy");
    
    auto event_bus = ctx.getEventBus();
    auto policy_engine = std::make_unique<DefaultPolicyEngine>();
    
    // Get DownloadPolicy from OtaContext (populated by CheckingState via Mapper)
    auto policy = ctx.getDownloadPolicy();
    if(!policy) {
        ctx.logWarn("[DOWNLOADING::do_action] No DownloadPolicy found, using defaults");
    } else {
        ctx.logDebug("[DOWNLOADING::do_action] DownloadPolicy applied - networkType=" + std::to_string(policy->getDownloadNetworkType()) + " timeout=" + std::to_string(policy->getDownloadTimeoutSeconds()) + "sec");
    }
    
    ctx.logInfo("Starting download...");
    
    // ==================== 下载带重试逻辑 ====================
    bool download_success = false;
    int max_retries = policy_engine->canRetryDownload(ctx, policy_engine->max_download_retry) ?
                      policy_engine->max_download_retry : 0;
    
    ctx.logDebug("[DOWNLOADING::do_action] Max download retries: " + std::to_string(max_retries));
    
    while (ctx.getDownloadRetryCount() <= max_retries) {
        ctx.logDebug("[DOWNLOADING::do_action] Download attempt: " + 
                    std::to_string(ctx.getDownloadRetryCount() + 1) + "/" + 
                    std::to_string(max_retries + 1));
        
        // 模拟下载过程
        bool this_attempt_success = true;
        for(int i = 0; i <= 100; i += 20) {
            ctx.setDownloadProgress(i);
            ctx.setOverallProgress(i);
            ctx.logDebug("Download: " + std::to_string(i) + "%");
            utils::TimeUtil::sleep(100);
            
            // 模拟可能的随机失败（用于测试重试逻辑）
            // if (i == 60 && rand() % 3 == 0) {
            //     this_attempt_success = false;
            //     break;
            // }
        }
        
        if (this_attempt_success) {
            download_success = true;
            ctx.logInfo("Download successful on attempt " + 
                       std::to_string(ctx.getDownloadRetryCount() + 1));
            break;
        } else {
            // 这是一个可恢复性失败
            ctx.logWarn("[DOWNLOADING::do_action] Retryable download failure detected");
            ctx.incDownloadRetryCount();
            
            // 检查是否可以继续重试
            if (ctx.getDownloadRetryCount() <= max_retries) {
                ctx.logInfo("[DOWNLOADING::do_action] Retrying download... (" + 
                           std::to_string(ctx.getDownloadRetryCount()) + "/" + 
                           std::to_string(max_retries) + ")");
                utils::TimeUtil::sleep(500);  // 重试前等待
                continue;
            } else {
                ctx.logError("[DOWNLOADING::do_action] Download retry limit exceeded");
                break;
            }
        }
    }
    
    if (!download_success) {
        ctx.logError("Download failed after all retries");
        
        // 发布下载错误给EventBus（由ErrorListener的onDownloadError处理转移）
        if (event_bus) {
            ota::DownloadErrorEvent error_event;
            error_event.error_code = 2001;
            error_event.error_message = "Download failed after retries";
            error_event.source = "DOWNLOADING";
            error_event.retry_count = ctx.getDownloadRetryCount();
            event_bus->publishDownloadError(error_event);
        }
        
        ctx.postEvent(Event::DOWNLOAD_FATAL_FAIL);
        return;
    }
    
    ctx.logInfo("Download complete!");
    ctx.setDownloadProgress(100);
    ctx.setOverallProgress(100);
    ctx.resetDownloadRetryCount();  // 重置重试计数以便下一阶段使用
    ctx.logDebug("[DOWNLOADING::do_action] END - Publishing DOWNLOAD_SUCCESS event");
    ctx.postEvent(Event::DOWNLOAD_SUCCESS);
}

void DownloadingState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::USER_CANCEL) {
        ctx.logInfo("DOWNLOADING: received USER_CANCEL, publishing DOWNLOAD_FATAL_FAIL");
        ctx.postEvent(Event::DOWNLOAD_FATAL_FAIL);
    } else if(event == Event::USER_PAUSE) {
        ctx.logInfo("DOWNLOADING: received USER_PAUSE");
        ctx.savePauseState(OtaMainState::DOWNLOADING, OtaSubState::DOWNLOAD_IN_PROGRESS,
                          PauseReason::USER_REQUEST);
        // Transition to PAUSED is handled by state machine
    }
}

void DownloadingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting DOWNLOADING state");
}

} // namespace ota
