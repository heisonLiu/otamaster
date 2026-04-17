#include "states/downloading_state.h"
#include "core/state_machine.h"
#include "core/config.h"

namespace ota {

void DownloadingState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Initializing download session...");
}

void DownloadingState::do_action(OtaContext& ctx) {
    ctx.log("  [Download] Starting firmware download...");
    
    // 从全局配置读取下载参数（由云端下发）
    const auto& cfg = OtaConfig::getInstance().download;
    
    ctx.log("  [Download] Config: timeout=" + std::to_string(cfg.timeout_ms) + "ms, "
            "retry=" + std::to_string(cfg.retry_count) + ", "
            "chunk_size=" + std::to_string(cfg.chunk_size / 1024 / 1024) + "MB, "
            "resume=" + std::string(cfg.enable_resume ? "enabled" : "disabled"));
    
    ctx.log("  [Download] Fetching upgrade package from cloud...");
    ctx.log("  [Download] Progress: 100% Complete");
    
    // 模拟下载完成（Step 4会用真实网络I/O替换）
    ctx.postEvent(Event::DOWNLOAD_SUCCESS);
}

void DownloadingState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::DOWNLOAD_SUCCESS) {
        ctx.log("  [Transition] Download successful, transitioning to VERIFYING");
        ctx.transitionTo(event);
    } else if (event == Event::DOWNLOAD_FAIL) {
        ctx.log("  [Transition] Download failed, transitioning to IDLE");
        ctx.transitionTo(event);
    }
}

void DownloadingState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving DOWNLOADING state");
}

} // namespace ota


