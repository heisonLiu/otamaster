#include "states/done_state.h"
#include "core/state_machine.h"

namespace ota {

void DoneState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Upgrade complete!");
    ctx.log("  [Result] All ECUs updated to latest version");
}

void DoneState::handleEvent(OtaContext& ctx, Event event) {
    // Terminal state - no transitions
}

void DoneState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving DONE state");
}

} // namespace ota
