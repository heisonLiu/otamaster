#pragma once

#include "../core/state_machine.h"
#include "../common/types.h"

namespace ota {

// ==================== ERROR状态 ====================
// 职责：处理升级过程中的错误，提供重试或取消选项

class ErrorState : public IState {
public:
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
    StateType type() const override { return StateType::ERROR; }
    std::string name() const override { return "ERROR"; }
};

} // namespace ota
