#ifndef OTA_STATES_INSTALLING_STATE_H
#define OTA_STATES_INSTALLING_STATE_H

#include "../core/state_machine.h"

namespace ota {

class InstallingState : public IState {
public:
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
    StateType type() const override { return StateType::INSTALLING; }
    std::string name() const override { return "INSTALLING"; }
};

} // namespace ota

#endif // OTA_STATES_INSTALLING_STATE_H
