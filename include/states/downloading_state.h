#pragma once

#include "../core/state_machine.h"
#include "../common/types.h"

namespace ota {

// ==================== DOWNLOADING状态 ====================
// 职责：从云端下载升级包、验证SHA256

class DownloadingState : public IState {
public:
    void onEntry(OtaContext& ctx) override;
    void do_action(OtaContext& ctx) override;
    void handleEvent(OtaContext& ctx, Event event) override;
    void onExit(OtaContext& ctx) override;
    StateType type() const override { return StateType::DOWNLOADING; }
    std::string name() const override { return "DOWNLOADING"; }
};

} // namespace ota
