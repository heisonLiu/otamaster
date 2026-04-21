#pragma once

#include "../core/state_machine.h"
#include "../common/types.h"

namespace ota {

// ==================== ROLLBACK状态 ====================
// 职责：执行回滊操作，恢复到升级前版本

class RollbackState : public IState {
public:
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
    StateType type() const override { return StateType::ROLLBACK; }
    std::string name() const override { return "ROLLBACK"; }
};

} // namespace ota
