#pragma once

#include "include/core/state_machine.h"

namespace ota {

// ==================== 暂停状态 ====================
// 职责：升级过程中的暂停状态，记住之前的状态并等待恢复
// 流程：任何状态 + USER_PAUSE → PAUSED
//      PAUSED + USER_RESUME → 恢复到之前的状态
//      PAUSED + USER_CANCEL → DONE
//      PAUSED + CONDITION_RECOVERED → 根据恢复条件决定恢复或取消
// 日志：记录暂停/恢复事件和之前的状态

class PausedState : public IState {
public:
    PausedState() {}
    ~PausedState() override = default;
    
    StateType type() const override { return StateType::PAUSED; }
    std::string name() const override { return "PAUSED"; }
    
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
};

} // namespace ota
