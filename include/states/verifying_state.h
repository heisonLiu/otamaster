#pragma once

#include "../core/state_machine.h"
#include "../common/types.h"

namespace ota {

// ==================== VERIFYING状态 ====================
// 职责：验证固件完整性、签名、解压等

class VerifyingState : public IState {
public:
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
    StateType type() const override { return StateType::VERIFYING; }
    std::string name() const override { return "VERIFYING"; }
};

} // namespace ota
