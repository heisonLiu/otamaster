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
            
            // 副作用：存储+日志+云端上报，ErrorListener不再负责状态路由
            if (event_bus) {
                ota::ErrorEvent error_event;
                error_event.error_code = 1001;
                error_event.error_message = "ProtocolManager not initialized";
                error_event.source = "CHECKING";
                event_bus->publishGenericError(error_event);
            }
            ctx.postEvent(Event::CHECK_FAIL);  // 状态自己决定转移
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
        ota::CheckUpgradeResponse check_resp;  // DTO
        if (!protocol_mgr->checkUpgrade(check_req, check_resp)) {
            ctx.logError("Failed to check upgrade");
            
            // 副作用：存储+日志+云端上报，ErrorListener不再负责状态路由
            if (event_bus) {
                ota::ErrorEvent error_event;
                error_event.error_code = 1002;
                error_event.error_message = "Failed to check upgrade from cloud";
                error_event.source = "CHECKING";
                event_bus->publishGenericError(error_event);
            }
            ctx.postEvent(Event::CHECK_FAIL);  // 状态自己决定转移
            return;
        }
        
        if (check_resp.getCode() != 20000 && check_resp.getCode() != 20001) {
            ctx.logError("Check upgrade returned error code: " + std::to_string(check_resp.getCode()));
            
            if (event_bus) {
                ota::ErrorEvent error_event;
                error_event.error_code = check_resp.getCode();
                error_event.error_message = "Cloud returned error: " + std::to_string(check_resp.getCode());
                error_event.source = "CHECKING";
                event_bus->publishGenericError(error_event);
            }
            ctx.postEvent(Event::CHECK_FAIL);  // 状态自己决定转移
            return;
        }
        
        ctx.logDebug("[CHECKING::do_action] Got response - SessionId: " + check_resp.getSessionId());
        ctx.setSessionId(check_resp.getSessionId());

        // Step 1.5: V1Mapper converts DTO → Domain objects, then set to context
        ctx.logDebug("[CHECKING::do_action] Mapping DTO to domain objects via V1Mapper");
        auto* mapper = VersionedMapper::GetMapper("v1");
        ctx.setUpgradeStrategy(mapper->parseUpgradeStrategy(check_resp));
        ctx.setDownloadPolicy(mapper->parseDownloadPolicy(check_resp));
        ctx.setInstallPolicy(mapper->parseInstallPolicy(check_resp));
        ctx.setDisplayPolicy(mapper->parseDisplayPolicy(check_resp));
        ctx.logDebug("[CHECKING::do_action] [OK] All policies mapped via V1Mapper");
        
        // Step 2: Create UpgradeTask
        ctx.logDebug("[CHECKING::do_action] Creating UpgradeTask from response");
        auto task = std::make_unique<UpgradeTask>();
        task->task_id = std::to_string(check_resp.getTaskId());
        ctx.setTaskId(check_resp.getTaskId());
        ctx.setStrategyId(check_resp.getStrategyId());
        ctx.setUpgradeMode(check_resp.getUpgradeMode());
        if (!check_resp.getBaselineVersion().empty()) {
            ctx.setBaselineVersion(check_resp.getBaselineVersion());
        }
        
        // 从云端下发的 downloadEcuList 填充 ECU 列表
        auto download_policy = ctx.getDownloadPolicy();
        if (download_policy) {
            for (const auto& item : download_policy->getDownloadEcuList()) {
                ECUId ecu;
                ecu.node_id = item.ecu_request_id;
                ecu.address = 0;  // 协议层无地址字段
                ecu.version = item.dst_pkg.target_version;
                task->ecu_list.push_back(ecu);
            }
        }
        
        ctx.setUpgradeTask(std::move(task));
        ctx.logInfo("Upgrade found! TaskId=" + std::to_string(check_resp.getTaskId()));
        
        // ==================== Step 2.5: PolicyEngine检查 ====================
        ctx.logDebug("[CHECKING::do_action] === PolicyEngine Validation ===");
        auto policy_engine = ctx.getPolicyEngine();
        
        // 检查任务是否有效
        if (!policy_engine->isTaskValid(ctx)) {
            ctx.logError("PolicyEngine: Task validation failed");
            ctx.setTaskExpired(true);
            ctx.postEvent(Event::TASK_INVALID);
            return;
        }
        ctx.logDebug("[CHECKING::do_action] [OK] PolicyEngine: Task is valid");
        
        // 检查是否可以下载
        if (!policy_engine->isDownloadAllowed(ctx)) {
            ctx.logWarn("PolicyEngine: Download not allowed by policy");
            ctx.postEvent(Event::TASK_INVALID);
            return;
        }
        ctx.logDebug("[CHECKING::do_action] [OK] PolicyEngine: Download is allowed");
        
        // ==================== Step 3: ConditionEngine评估 ====================
        ctx.logDebug("[CHECKING::do_action] === ConditionEngine Evaluation ===");
        auto condition_engine = ctx.getConditionEngine();
        
        // 构建升级前的条件检查
        auto pre_download_conditions = buildPreDownloadConditions();
        
        // 注册下载前条件检查器（对应 buildPreDownloadConditions 所需的两个条件）
        // 注：ctx.getDownloadPolicy()->getPreDownloadConditions() 是云端 CAN 信号级条件规则，
        //     需要信号名→ConditionType 映射层才能接入 ConditionEngine，暂用本地模拟值
        condition_engine->registerChecker(ConditionType::NETWORK_AVAILABLE, 
            []() { return true; });  // 模拟：网络可用
        condition_engine->registerChecker(ConditionType::SUFFICIENT_STORAGE, 
            []() { return true; });  // 模拟：存储空间充足
        
        // 评估条件
        if (!condition_engine->evaluate(pre_download_conditions)) {
            auto failed_conditions = condition_engine->getFailedConditions(pre_download_conditions);
            ctx.logWarn("ConditionEngine: Pre-download conditions not met");
            for(auto& cond : failed_conditions) {
                ctx.logWarn("  - Failed condition: " + std::to_string(static_cast<int>(cond)));
            }
            ctx.postEvent(Event::CHECK_FAIL);
            return;
        }
        ctx.logDebug("[CHECKING::do_action] [OK] ConditionEngine: All conditions met");
        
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

