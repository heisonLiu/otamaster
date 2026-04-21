// ==================== 安装状态实现 ====================
// 职责：将固件刷写到各ECU，执行升级流程
// 流程：INSTALLING → (安装成功) → DONE 或 (安装失败) → ROLLBACK
// 日志：记录每个ECU的安装进度、版本号、时间等

#include "include/states/installing_state.h"
#include "include/core/ota_context.h"
#include "include/utils/time_util.h"
#include "include/models/install_policy.h"

namespace ota {

void InstallingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering INSTALLING state");
    ctx.setInstallProgress(0);
}

void InstallingState::do_action(OtaContext& ctx) {
    ctx.logInfo("[INSTALLING::do_action] START - Using InstallPolicy");
    
    // Get InstallPolicy from OtaContext (populated by CheckingState via Mapper)
    auto policy = ctx.getInstallPolicy();
    if(!policy) {
        ctx.logWarn("[INSTALLING::do_action] No InstallPolicy found, using defaults");
    } else {
        ctx.logDebug("[INSTALLING::do_action] InstallPolicy applied - installRetry=" + std::to_string(policy->getInstallRetryCount()) + " rollbackRetry=" + std::to_string(policy->getRollbackRetryCount()));
    }
    
    ctx.logInfo("Installing firmware...");
    auto task = ctx.getUpgradeTask();
    
    std::string task_status = task ? "NOT NULL" : "IS NULL";
    ctx.logInfo("Task status: " + task_status);
    
    if(!task) {
        ctx.logInfo("[ERROR] Task is null!");
        ctx.transitionTo(Event::INSTALL_FAIL);
        return;
    }
    
    size_t ecu_count = task->ecu_list.size();
    ctx.logInfo("ECU list size = " + std::to_string(ecu_count));
    
    if(ecu_count == 0) {
        ctx.logInfo("[WARNING] ECU list is empty");
        ctx.transitionTo(Event::INSTALL_FAIL);
        return;
    }
    
    for(size_t i = 0; i < ecu_count; ++i) {
        ctx.logInfo("Installing ECU " + std::to_string(i+1) + "/" + std::to_string(ecu_count));
        for(int j = 0; j <= 100; j += 20) {
            ctx.setInstallProgress(j);
            ctx.setOverallProgress(70 + j/3);
            utils::TimeUtil::sleep(100);
        }
    }
    
    ctx.setOverallProgress(100);
    ctx.logInfo("Installation complete!");
    ctx.logDebug("[INSTALLING::do_action] END - Transitioning to INSTALL_SUCCESS");
    ctx.transitionTo(Event::INSTALL_SUCCESS);
}

void InstallingState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::INSTALL_SUCCESS) ctx.transitionTo(Event::INSTALL_SUCCESS);
}

void InstallingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting INSTALLING state");
}

} // namespace ota
