#pragma once

#include "include/core/state_machine.h"

namespace ota {

// ==================== 等待安装确认状态 ====================
// 职责：等待用户确认是否安装升级包
// 流程：WAIT_INSTALL_CONFIRM → (用户确认) → INSTALLING
//                           或 (用户取消) → DONE/ROLLBACK
// 日志：记录用户确认/拒绝、超时等

class WaitInstallConfirmState : public IState {
public:
    WaitInstallConfirmState() {}
    ~WaitInstallConfirmState() override = default;
    
    StateType type() const override { return StateType::WAIT_INSTALL_CONFIRM; }
    std::string name() const override { return "WAIT_INSTALL_CONFIRM"; }
    
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
};

} // namespace ota
