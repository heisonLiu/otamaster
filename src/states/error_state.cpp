#include "states/error_state.h"
#include "core/state_machine.h"

namespace ota {

void ErrorState::onEntry(OtaContext& ctx) {
    ctx.log("  [Error] Upgrade failed. Enter ERROR state.");
}

void ErrorState::do_action(OtaContext& ctx) {
    // ERROR state - waiting for external command (retry or abort)
    ctx.log("  [Info] Waiting for user action (RETRY or CANCEL)...");
}

void ErrorState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::RETRY) {
        ctx.log("  [Transition] Retrying upgrade, transitioning to CHECKING");
        ctx.transitionTo(event);
    } else if (event == Event::USER_CANCEL) {
        ctx.log("  [Transition] User cancelled, transitioning to IDLE");
        ctx.transitionTo(event);
    }
}

void ErrorState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving ERROR state");
}

} // namespace ota


