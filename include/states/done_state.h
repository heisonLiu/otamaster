#pragma once

#include "../core/state_machine.h"
#include "../common/types.h"

namespace ota {

// ==================== DONE状态 ====================
// 职责：升级完成、上报结果、清理资源

class DoneState : public IState {
public:
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
    StateType type() const override { return StateType::DONE; }
    std::string name() const override { return "DONE"; }
};

} // namespace ota
