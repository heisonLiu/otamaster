// ==================== 下载状态实现 ====================
// 职责：从云端或镜像服务器下载固件包，每次调用推进一步（10%）
// 流程：DOWNLOADING → (下载成功) → VERIFYING 或 (下载失败) → ERROR
// 执行模型：do_action 只推进一步，然后 post DOWNLOAD_PROGRESS（自循环）或 DOWNLOAD_SUCCESS
// 中断处理：USER_CANCEL/USER_PAUSE/NETWORK_LOST 由状态表处理，do_action 不感知

#include "include/states/downloading_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"

namespace ota {

void DownloadingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering DOWNLOADING state");
    ctx.setDownloadProgress(0);
    ctx.setSubState(OtaSubState::DOWNLOAD_IN_PROGRESS);
}

void DownloadingState::do_action(OtaContext& ctx) {
    ctx.logDebug("[DOWNLOADING] step executing");

    int progress = ctx.getDownloadProgress();

    // 推进一步
    progress += 10;
    ctx.setDownloadProgress(progress);
    ctx.setOverallProgress(progress);

    ctx.logDebug("Download: " + std::to_string(progress) + "%");

    // 模拟耗时
    utils::TimeUtil::sleep(100);

    // 每步结束，立即把控制权交还给事件系统
    if (progress >= 100) {
        ctx.logInfo("Download complete!");
        ctx.resetDownloadRetryCount();
        ctx.postEvent(Event::DOWNLOAD_SUCCESS);
    } else {
        ctx.postEvent(Event::DOWNLOAD_PROGRESS);  // 驱动下一步
    }
}

void DownloadingState::handleEvent(OtaContext& ctx, Event event) {
    // USER_CANCEL → CANCELLED, USER_PAUSE → PAUSED, NETWORK_LOST → PAUSED
    // 均由状态表在 processEventQueue 中直接处理，此处无需自定义路由
    ctx.logDebug("[DOWNLOADING::handleEvent] Unhandled event: " + std::string(eventToString(event)));
}

void DownloadingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting DOWNLOADING state");
}

} // namespace ota
