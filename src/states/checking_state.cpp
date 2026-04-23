// ==================== 检查状态实现 ====================
// 职责：预检查升级任务、验证策略、评估条件、从云端获取升级信息
// 流程：CHECKING → (检查成功) → DOWNLOADING 或 (检查失败) → ERROR
// 日志：记录任务ID、策略、ECU列表等检查结果

#include "include/core/ota_context.h"
#include "include/states/checking_state.h"
#include "include/utils/time_util.h"
#include "include/protocol/protocol_manager.h"
#include "include/report/report_service.h"
#include "include/core/event_bus.h"
#include "include/core/policy_engine.h"
#include "include/core/condition_engine.h"
#include "include/dto/mapper/versioned_mapper.h"
#include <memory>

namespace ota {

void CheckingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering CHECKING state");
}

void CheckingState::do_action(OtaContext& ctx) {
    ctx.logInfo("[CHECKING::do_action] START - Calling ProtocolManager to check upgrade...");
    
    // Get protocol manager and report service from context
    auto protocol_mgr = ctx.getProtocolManager();
    auto report_svc = ctx.getReportService();
    auto event_bus = ctx.getEventBus();
    
    if (!protocol_mgr) {
        ctx.logError("ProtocolManager not initialized");
        
        // 发布错误事件给EventBus（由ErrorListener决定是否转移）
        if (event_bus) {
            ota::ErrorEvent error_event;
            error_event.error_code = 1001;
            error_event.error_message = "ProtocolManager not initialized";
            error_event.source = "CHECKING";
            event_bus->publishGenericError(error_event);
        }
        return;
    }
    
    // Step 1: Call ProtocolManager to check for upgrades
    ota::CheckUpgradeRequest check_req;
    check_req.command_id = 1;
    check_req.config_version = "CONF_20251027";
    check_req.vehicle_display_version = "V1.0.0";
    check_req.ecu_list = "[]";  // Mock ECU list
    check_req.timestamp = 1705824000;
    
    ctx.logDebug("[CHECKING::do_action] Calling protocol_mgr->checkUpgrade()");
    ota::CheckUpgradeResponse check_resp;
    if (!protocol_mgr->checkUpgrade(check_req, check_resp)) {
        ctx.logError("Failed to check upgrade");
        
        // 发布错误事件给EventBus（由ErrorListener决定是否转移）
        if (event_bus) {
            ota::ErrorEvent error_event;
            error_event.error_code = 1002;
            error_event.error_message = "Failed to check upgrade from cloud";
            error_event.source = "CHECKING";
            event_bus->publishGenericError(error_event);
        }
        return;
    }
    
    if (check_resp.code != 20000 && check_resp.code != 20001) {
        ctx.logError("Check upgrade returned error code: " + std::to_string(check_resp.code));
        
        // 发布错误事件给EventBus（由ErrorListener决定是否转移）
        if (event_bus) {
            ota::ErrorEvent error_event;
            error_event.error_code = check_resp.code;
            error_event.error_message = "Cloud returned error: " + std::to_string(check_resp.code);
            error_event.source = "CHECKING";
            event_bus->publishGenericError(error_event);
        }
        return;
    }
    
    ctx.logDebug("[CHECKING::do_action] Got response - SessionId: " + check_resp.session_id);
    ctx.setSessionId(check_resp.session_id);
    
    // Step 1.5: Extract policies from ProtocolManager and set to context
    ctx.logDebug("[CHECKING::do_action] Extracting policies from protocol manager");
    auto download_policy = protocol_mgr->getDownloadPolicy();
    auto install_policy = protocol_mgr->getInstallPolicy();
    auto display_policy = protocol_mgr->getDisplayPolicy();
    auto upgrade_strategy = protocol_mgr->getUpgradeStrategy();
    
    if(download_policy) {
        ctx.setDownloadPolicy(download_policy);
        ctx.logDebug("[CHECKING::do_action] ✓ DownloadPolicy set");
    }
    if(install_policy) {
        ctx.setInstallPolicy(install_policy);
        ctx.logDebug("[CHECKING::do_action] ✓ InstallPolicy set");
    }
    if(display_policy) {
        ctx.setDisplayPolicy(display_policy);
        ctx.logDebug("[CHECKING::do_action] ✓ DisplayPolicy set");
    }
    if(upgrade_strategy) {
        ctx.setUpgradeStrategy(upgrade_strategy);
        ctx.logDebug("[CHECKING::do_action] ✓ UpgradeStrategy set");
    }
    
    // Step 2: Create UpgradeTask
    ctx.logDebug("[CHECKING::do_action] Creating UpgradeTask from response");
    auto task = std::make_unique<UpgradeTask>();
    task->task_id = std::to_string(check_resp.task_id);
    ctx.setTaskId(check_resp.task_id);
    ctx.setStrategyId(check_resp.strategy_id);
    ctx.setUpgradeMode(check_resp.upgrade_mode);
    if (!check_resp.baseline_version.empty()) {
        ctx.setBaselineVersion(check_resp.baseline_version);
    }
    
    // Add ECU to list
    ECUId ecu;
    ecu.node_id = "MCU";
    ecu.address = 0x74;
    ecu.version = "v1.0.0";
    task->ecu_list.push_back(ecu);
    
    ctx.setUpgradeTask(std::move(task));
    ctx.logInfo("Upgrade found! TaskId=" + std::to_string(check_resp.task_id));
    
    // ==================== Step 2.5: PolicyEngine检查 ====================
    ctx.logDebug("[CHECKING::do_action] === PolicyEngine Validation ===");
    auto policy_engine = std::make_unique<DefaultPolicyEngine>();
    
    // 检查任务是否有效
    if (!policy_engine->isTaskValid(ctx)) {
        ctx.logError("PolicyEngine: Task validation failed");
        ctx.setTaskExpired(true);
        ctx.postEvent(Event::TASK_INVALID);
        return;
    }
    ctx.logDebug("[CHECKING::do_action] ✓ PolicyEngine: Task is valid");
    
    // 检查是否可以下载
    if (!policy_engine->isDownloadAllowed(ctx)) {
        ctx.logWarn("PolicyEngine: Download not allowed by policy");
        ctx.postEvent(Event::TASK_INVALID);
        return;
    }
    ctx.logDebug("[CHECKING::do_action] ✓ PolicyEngine: Download is allowed");
    
    // ==================== Step 3: ConditionEngine评估 ====================
    ctx.logDebug("[CHECKING::do_action] === ConditionEngine Evaluation ===");
    auto condition_engine = std::make_unique<DefaultConditionEngine>();
    
    // 构建升级前的条件检查
    auto pre_download_conditions = buildPreDownloadConditions();
    
    // 注册默认的条件检查器（返回true表示满足）
    condition_engine->registerChecker(ConditionType::VEHICLE_SPEED, 
        []() { return true; });  // 模拟：速度 < 5 km/h
    condition_engine->registerChecker(ConditionType::PARKING_STATUS, 
        []() { return true; });  // 模拟：已停泊
    condition_engine->registerChecker(ConditionType::SOC_LEVEL, 
        []() { return true; });  // 模拟：SOC >= 40%
    condition_engine->registerChecker(ConditionType::NETWORK_AVAILABLE, 
        []() { return true; });  // 模拟：网络可用
    
    // 评估条件
    if (!condition_engine->evaluate(pre_download_conditions)) {
        auto failed_conditions = condition_engine->getFailedConditions(pre_download_conditions);
        ctx.logWarn("ConditionEngine: Pre-download conditions not met");
        for(auto& cond : failed_conditions) {
            ctx.logWarn("  - Failed condition: " + std::to_string(static_cast<int>(cond)));
        }
        
        // 暂停升级，等待条件恢复
        ctx.savePauseState(OtaMainState::CHECKING, OtaSubState::CHECK_REQUESTING, 
                          PauseReason::CONDITION_NOT_MET);
        ctx.setPendingDownloadConfirm(true);
        ctx.postEvent(Event::CONDITION_NOT_MET);
        return;
    }
    ctx.logDebug("[CHECKING::do_action] ✓ ConditionEngine: All conditions met");
    
    // Step 4: Report vehicle state
    if (report_svc) {
        ctx.logDebug("[CHECKING::do_action] Reporting vehicle state");
        ota::VehicleStateReport state_report;
        state_report.upgrade_state = "Check_Successed";
        state_report.upgrade_desc = "0";
        state_report.baseline_version = ctx.getBaselineVersion().empty() ? "V1.0.0" : ctx.getBaselineVersion();
        state_report.vehicle_display_version = "V1.0.0";
        
        if (!report_svc->reportVehicleState(state_report)) {
            ctx.logWarn("Failed to report vehicle state");
        }
    }
    
    utils::TimeUtil::sleep(300);
    
    ctx.logDebug("[CHECKING::do_action] END - Publishing CHECK_SUCCESS event");
    ctx.logDebug("  Next state will be WAIT_DOWNLOAD_CONFIRM");
    ctx.logDebug("  WAIT_DOWNLOAD_CONFIRM will check UpgradeStrategy.autoDownload to decide");
    std::cout << "\n===== [CHECKING] About to postEvent(CHECK_SUCCESS) =====\n" << std::endl;
    ctx.postEvent(Event::CHECK_SUCCESS);  // 总是转移到WAIT_DOWNLOAD_CONFIRM
    std::cout << "===== [CHECKING] postEvent(CHECK_SUCCESS) CALLED =====\n" << std::endl;
}

void CheckingState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::USER_CANCEL) {
        ctx.logInfo("CHECKING: received USER_CANCEL, publishing CHECK_FAIL");
        ctx.postEvent(Event::CHECK_FAIL);
    }
}

void CheckingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting CHECKING state");
}

} // namespace ota

