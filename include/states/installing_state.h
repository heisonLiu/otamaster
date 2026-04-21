#pragma once

#include "../core/state_machine.h"
#include "../common/types.h"

namespace ota {

// ==================== INSTALLING状态 ====================
// 职责：进入OTA模式、刷写ECU固件、等待刷写完成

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
