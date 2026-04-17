#include "states/rollback_state.h"
#include "core/state_machine.h"

namespace ota {

void RollbackState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Starting rollback procedure...");
}

void RollbackState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::ROLLBACK_SUCCESS) {
        ctx.log("  [Transition] Rollback successful, transitioning to DONE");
        ctx.transitionTo(event);
    } else if (event == Event::ROLLBACK_FAIL) {
        ctx.log("  [Transition] Rollback failed, transitioning to ERROR");
        ctx.transitionTo(event);
    }
}

void RollbackState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving ROLLBACK state");
}

} // namespace ota


