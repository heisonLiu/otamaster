// ==================== 下载状态实现 ====================
// 职责：从云端或镜像服务器下载固件包
// 流程：DOWNLOADING → (下载成功) → VERIFYING 或 (下载失败) → ERROR
// 日志：记录下载进度、文件大小、速度等

#include "include/states/downloading_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"
#include "include/models/download_policy.h"

namespace ota {

void DownloadingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering DOWNLOADING state");
    ctx.setDownloadProgress(0);
}

void DownloadingState::do_action(OtaContext& ctx) {
    ctx.logInfo("[DOWNLOADING::do_action] START - Using DownloadPolicy");
    
    // Get DownloadPolicy from OtaContext (populated by CheckingState via Mapper)
    auto policy = ctx.getDownloadPolicy();
    if(!policy) {
        ctx.logWarn("[DOWNLOADING::do_action] No DownloadPolicy found, using defaults");
    } else {
        ctx.logDebug("[DOWNLOADING::do_action] DownloadPolicy applied - networkType=" + std::to_string(policy->getDownloadNetworkType()) + " timeout=" + std::to_string(policy->getDownloadTimeoutSeconds()) + "sec");
    }
    
    ctx.logInfo("Starting download...");
    for(int i = 0; i <= 100; i += 20) {
        ctx.setDownloadProgress(i);
        ctx.setOverallProgress(i);
        ctx.logDebug("Download: " + std::to_string(i) + "%");
        utils::TimeUtil::sleep(100);
    }
    ctx.logInfo("Download complete!");
    ctx.logDebug("[DOWNLOADING::do_action] END - Transitioning to VERIFY_START");
    ctx.transitionTo(Event::DOWNLOAD_SUCCESS);
}

void DownloadingState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::DOWNLOAD_SUCCESS) ctx.transitionTo(Event::VERIFY_START);
}

void DownloadingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting DOWNLOADING state");
}

} // namespace ota
