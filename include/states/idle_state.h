#pragma once

#include "../core/state_machine.h"
#include "../common/types.h"

namespace ota {

// ==================== IDLE状态 ====================
// 职责：初始状态，等待升级触发

class IdleState : public IState {
public:
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
    StateType type() const override { return StateType::IDLE; }
    std::string name() const override { return "IDLE"; }
};

} // namespace ota
