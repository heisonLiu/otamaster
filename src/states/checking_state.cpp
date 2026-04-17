#include "states/checking_state.h"
#include "core/state_machine.h"

namespace ota {

void CheckingState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Starting precondition checks (battery, vehicle speed, gear...)");
    ctx.log("  [Check] Battery: 85% OK");
    ctx.log("  [Check] Vehicle Speed: 0 km/h OK");
    ctx.log("  [Check] Gear: P OK");
}

void CheckingState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::PRECHECK_SUCCESS) {
        ctx.log("  [Transition] Checks passed, transitioning to DOWNLOADING");
        ctx.transitionTo(event);
    } else if (event == Event::PRECHECK_FAIL) {
        ctx.log("  [Transition] Checks failed, transitioning to IDLE");
        ctx.transitionTo(event);
    }
}

void CheckingState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving CHECKING state");
}

} // namespace ota


