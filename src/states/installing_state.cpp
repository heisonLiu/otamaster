#include "states/installing_state.h"
#include "core/state_machine.h"

namespace ota {

void InstallingState::onEntry(OtaContext& ctx) {
    ctx.log("  [Action] Starting ECU firmware flashing...");
    ctx.log("  [ECU] TCU: Flashing... 100% OK");
    ctx.log("  [ECU] MCU: Flashing... 100% OK");
}

void InstallingState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::INSTALL_SUCCESS) {
        ctx.log("  [Transition] Installation successful, transitioning to DONE");
        ctx.transitionTo(event);
    } else if (event == Event::INSTALL_FAIL) {
        ctx.log("  [Transition] Installation failed, transitioning to ERROR");
        ctx.transitionTo(event);
    }
}

void InstallingState::onExit(OtaContext& ctx) {
    ctx.log("  [Action] Leaving INSTALLING state");
}

} // namespace ota


