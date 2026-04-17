#include "states/downloading_state.h"
#include "core/state_machine.h"

namespace ota {

void DownloadingState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Starting firmware download...");
    ctx.log("  [Download] Fetching upgrade package from cloud...");
    ctx.log("  [Download] Progress: 100% Complete");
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


