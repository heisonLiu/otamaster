#include "states/idle_state.h"
#include "core/state_machine.h"

namespace ota {

void IdleState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Entering IDLE state, waiting for cloud task...");
}

void IdleState::do_action(OtaContext& ctx) {
    // IDLE state - no action, just wait
}

void IdleState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::CLOUD_TASK) {
        ctx.log("  [Transition] Received CLOUD_TASK, transitioning to CHECKING");
        ctx.transitionTo(event);
    }
}

void IdleState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving IDLE state");
}

} // namespace ota


