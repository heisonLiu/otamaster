#pragma once

#include "include/core/state_machine.h"

namespace ota {

// ==================== 等待下载确认状态 ====================
// 职责：等待用户确认是否下载固件包
// 流程：WAIT_DOWNLOAD_CONFIRM → (用户确认) → DOWNLOADING
//                            或 (用户取消) → DONE
//                            或 (超时) → 根据策略自动或取消
// 日志：记录用户确认/拒绝、超时等

class WaitDownloadConfirmState : public IState {
public:
    WaitDownloadConfirmState() {}
    ~WaitDownloadConfirmState() override = default;
    
    StateType type() const override { return StateType::WAIT_DOWNLOAD_CONFIRM; }
    std::string name() const override { return "WAIT_DOWNLOAD_CONFIRM"; }
    
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
};

} // namespace ota
