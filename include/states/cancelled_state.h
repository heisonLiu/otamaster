#pragma once

#include "../core/state_machine.h"
#include "../common/types.h"

namespace ota {

// ==================== CANCELLED状态 ====================
// 职责：升级被取消、上报结果、清理资源
// 与DONE的区别：final_result设为CANCELLED_BY_USER/CANCELLED_BY_CLOUD

class CancelledState : public IState {
public:
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
    StateType type() const override { return StateType::CANCELLED; }
    std::string name() const override { return "CANCELLED"; }
};

} // namespace ota
