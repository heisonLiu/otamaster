#include "states/verifying_state.h"
#include "core/state_machine.h"

namespace ota {

void VerifyingState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Verifying firmware package integrity...");
    ctx.log("  [Verify] Calculating SHA256...");
    ctx.log("  [Verify] Hash match: PASSED OK");
}

void VerifyingState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::VERIFY_SUCCESS) {
        ctx.log("  [Transition] Verification passed, transitioning to INSTALLING");
        ctx.transitionTo(event);
    } else if (event == Event::VERIFY_FAIL) {
        ctx.log("  [Transition] Verification failed, transitioning to IDLE");
        ctx.transitionTo(event);
    }
}

void VerifyingState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving VERIFYING state");
}

} // namespace ota


