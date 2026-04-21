#pragma once

#include "../core/state_machine.h"
#include "../common/types.h"

namespace ota {

// ==================== CHECKING状态 ====================
// 职责：检测升级任务、验证前置条件

class CheckingState : public IState {
public:
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
    StateType type() const override { return StateType::CHECKING; }
    std::string name() const override { return "CHECKING"; }
};

} // namespace ota
