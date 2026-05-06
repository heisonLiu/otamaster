// ==================== OTA Master 主程序入口 ====================
// 职责：整个云端与OTA升级流程的引擎
// 流程：IDLE → CHECKING → DOWNLOADING → VERIFYING → INSTALLING → DONE
// 日志：记录整个升级流程的事件和状态转移

#include <iostream>
#include <memory>
#include "include/common/types.h"
#include "include/common/events.h"
#include "include/common/constants.h"
#include "include/core/state_machine.h"
#include "include/core/ota_context.h"
#include "include/core/event_bus.h"
#include "include/core/error_listener.h"
#include "include/states/idle_state.h"
#include "include/states/checking_state.h"
#include "include/states/wait_download_confirm_state.h"
#include "include/states/downloading_state.h"
#include "include/states/verifying_state.h"
#include "include/states/wait_install_confirm_state.h"
#include "include/states/installing_state.h"
#include "include/states/paused_state.h"
#include "include/states/rollback_state.h"
#include "include/states/error_state.h"
#include "include/states/done_state.h"
#include "include/states/cancelled_state.h"
#include "include/utils/logger.h"
#include "include/utils/storage_manager.h"
#include "include/enums/error_code.h"
#include "include/protocol/protocol_manager.h"
#include "include/report/report_service.h"

using namespace ota;
std::unique_ptr<IState> StateMachine::createState(StateType type) const {
    switch(type) {
        case StateType::IDLE:
            return std::make_unique<IdleState>();
        case StateType::CHECKING:
            return std::make_unique<CheckingState>();
        case StateType::WAIT_DOWNLOAD_CONFIRM:
            return std::make_unique<WaitDownloadConfirmState>();
        case StateType::DOWNLOADING:
            return std::make_unique<DownloadingState>();
        case StateType::VERIFYING:
            return std::make_unique<VerifyingState>();
        case StateType::WAIT_INSTALL_CONFIRM:
            return std::make_unique<WaitInstallConfirmState>();
        case StateType::INSTALLING:
            return std::make_unique<InstallingState>();
        case StateType::PAUSED:
            return std::make_unique<PausedState>();
        case StateType::ROLLBACK:
            return std::make_unique<RollbackState>();
        case StateType::ERROR:
            return std::make_unique<ErrorState>();
        case StateType::DONE:
            return std::make_unique<DoneState>();
        case StateType::CANCELLED:
            return std::make_unique<CancelledState>();
        default:
            return std::make_unique<IdleState>();
    }
}

// [main] OTA Master主程序流程
// - 第50行：创建状态机和上下文
// - 第60行：定义了全部13条事件转移规则
// - 第90行：触发升级流程
// - 最后7行：打印最终统计信息
int main() {
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "  OTA Master - Phase 1+2+3 Framework Demo" << std::endl;
    std::cout << "  State Machine: 8 states, Event-driven, Persistent Storage" << std::endl;
    std::cout << std::string(80, '=') << "\n" << std::endl;
    
    // 设置日志
    ota::utils::Logger::getInstance().setLevel(ota::utils::Logger::DEBUG);
    
    // ==================== Phase 3: 初始化存储和事件系统 ====================
    std::cout << "\n[INIT] Setting up Phase 3 components (Storage + Event Bus)...\n" << std::endl;
    
    auto storage = std::make_shared<ota::utils::StorageManager>();
    auto event_bus = std::make_shared<ota::EventBus>();
    
    // 检查是否有保存的OTA状态
    ota::utils::OtaStateSnapshot saved_snapshot;
    bool has_saved_state = storage->hasState();
    
    if (has_saved_state && storage->loadState(saved_snapshot)) {
        std::cout << "[INIT] [OK] Found saved OTA state - will restore" << std::endl;
    } else {
        std::cout << "[INIT] [OK] No saved state - starting fresh from IDLE" << std::endl;
    }
    
    // ==================== 状态转移表（~35条，量产级） ====================
    // 核心原则：
    // 1. USER_CANCEL -> CANCELLED（不是DONE）
    // 2. 确认超时 -> IDLE（不是下一阶段）+ pending flag
    // 3. Retryable Fail 不在表中（内部处理）
    // 4. TASK_INVALID/NETWORK_LOST -> 系统级处理
    // 5. DONE/CANCELLED onEnter -> cleanupContext() -> IDLE
    ota::StateMachine sm;
    
    // ==================== IDLE ====================
    sm.add(ota::StateType::IDLE, ota::Event::START_UPGRADE, ota::StateType::CHECKING);
    
    // ==================== CHECKING ====================
    sm.add(ota::StateType::CHECKING, ota::Event::CHECK_SUCCESS, ota::StateType::WAIT_DOWNLOAD_CONFIRM);
    sm.add(ota::StateType::CHECKING, ota::Event::CHECK_FAIL, ota::StateType::ERROR);
    sm.add(ota::StateType::CHECKING, ota::Event::USER_CANCEL, ota::StateType::CANCELLED);
    sm.add(ota::StateType::CHECKING, ota::Event::TASK_INVALID, ota::StateType::CANCELLED);
    
    // ==================== WAIT_DOWNLOAD_CONFIRM ====================
    sm.add(ota::StateType::WAIT_DOWNLOAD_CONFIRM, ota::Event::USER_CONFIRM_DOWNLOAD, ota::StateType::DOWNLOADING);
    sm.add(ota::StateType::WAIT_DOWNLOAD_CONFIRM, ota::Event::USER_CANCEL, ota::StateType::CANCELLED);
    sm.add(ota::StateType::WAIT_DOWNLOAD_CONFIRM, ota::Event::DOWNLOAD_CONFIRM_TIMEOUT, ota::StateType::IDLE);  // 关键改正：回IDLE，不是DOWNLOADING
    sm.add(ota::StateType::WAIT_DOWNLOAD_CONFIRM, ota::Event::TASK_INVALID, ota::StateType::CANCELLED);
    
    // ==================== DOWNLOADING ====================
    sm.add(ota::StateType::DOWNLOADING, ota::Event::DOWNLOAD_SUCCESS, ota::StateType::VERIFYING);
    sm.add(ota::StateType::DOWNLOADING, ota::Event::DOWNLOAD_FATAL_FAIL, ota::StateType::ERROR);
    sm.add(ota::StateType::DOWNLOADING, ota::Event::DOWNLOAD_PROGRESS, ota::StateType::DOWNLOADING); // 自循环：每步推进一次
    sm.add(ota::StateType::DOWNLOADING, ota::Event::USER_PAUSE, ota::StateType::PAUSED);
    sm.add(ota::StateType::DOWNLOADING, ota::Event::USER_CANCEL, ota::StateType::CANCELLED);
    sm.add(ota::StateType::DOWNLOADING, ota::Event::NETWORK_LOST, ota::StateType::PAUSED);
    sm.add(ota::StateType::DOWNLOADING, ota::Event::TASK_INVALID, ota::StateType::CANCELLED);
    
    // ==================== VERIFYING ====================
    sm.add(ota::StateType::VERIFYING, ota::Event::VERIFY_SUCCESS, ota::StateType::WAIT_INSTALL_CONFIRM);
    sm.add(ota::StateType::VERIFYING, ota::Event::VERIFY_FATAL_FAIL, ota::StateType::ERROR);
    sm.add(ota::StateType::VERIFYING, ota::Event::TASK_INVALID, ota::StateType::CANCELLED);
    // 注意：VERIFY_RETRYABLE_FAIL 不在表中，在VerifyingState::do_action()中处理
    // 注意：校验中不支持暂停，USER_PAUSE 不在表中
    
    // ==================== WAIT_INSTALL_CONFIRM ====================
    sm.add(ota::StateType::WAIT_INSTALL_CONFIRM, ota::Event::USER_CONFIRM_INSTALL, ota::StateType::INSTALLING);
    sm.add(ota::StateType::WAIT_INSTALL_CONFIRM, ota::Event::USER_CANCEL, ota::StateType::CANCELLED);
    sm.add(ota::StateType::WAIT_INSTALL_CONFIRM, ota::Event::INSTALL_CONFIRM_TIMEOUT, ota::StateType::IDLE);  // 关键改正：回IDLE，不是INSTALLING
    sm.add(ota::StateType::WAIT_INSTALL_CONFIRM, ota::Event::USER_PAUSE, ota::StateType::PAUSED);
    sm.add(ota::StateType::WAIT_INSTALL_CONFIRM, ota::Event::TASK_INVALID, ota::StateType::CANCELLED);
    
    // ==================== INSTALLING ====================
    sm.add(ota::StateType::INSTALLING, ota::Event::INSTALL_SUCCESS, ota::StateType::DONE);
    sm.add(ota::StateType::INSTALLING, ota::Event::INSTALL_FATAL_FAIL, ota::StateType::ROLLBACK);
    sm.add(ota::StateType::INSTALLING, ota::Event::USER_CANCEL, ota::StateType::ROLLBACK);
    sm.add(ota::StateType::INSTALLING, ota::Event::TASK_INVALID, ota::StateType::CANCELLED);
    // 注意：INSTALL_RETRYABLE_FAIL 不在表中，在InstallingState::do_action()中处理
    // 注意：安装中不支持暂停，USER_PAUSE 不在表中
    
    // ==================== PAUSED ====================
    sm.add(ota::StateType::PAUSED, ota::Event::USER_CANCEL, ota::StateType::CANCELLED);
    // 恢复路径在 PausedState::handleEvent 中通过 ctx.changeState() 直接跳回前序状态（绕过转移表）
    // - USER_RESUME       → 恢复到 paused_from_state（用户手动恢复）
    // - CONDITION_RECOVERED → 重新评估条件，满足则自动恢复
    // - NETWORK_RECOVERED 复用 CONDITION_RECOVERED 路径（PauseReason::NETWORK_LOST）
    
    // ==================== ROLLBACK ====================
    sm.add(ota::StateType::ROLLBACK, ota::Event::ROLLBACK_SUCCESS, ota::StateType::DONE);
    sm.add(ota::StateType::ROLLBACK, ota::Event::ROLLBACK_FAIL, ota::StateType::ERROR);
    
    // ==================== ERROR ====================
    sm.add(ota::StateType::ERROR, ota::Event::RETRY, ota::StateType::IDLE);
    sm.add(ota::StateType::ERROR, ota::Event::USER_CANCEL, ota::StateType::CANCELLED);
    
    // ==================== DONE / CANCELLED ====================
    // 这些状态的onEntry会自动发布AUTO_CLEANUP事件，转移回IDLE
    sm.add(ota::StateType::DONE, ota::Event::AUTO_CLEANUP, ota::StateType::IDLE);
    sm.add(ota::StateType::CANCELLED, ota::Event::AUTO_CLEANUP, ota::StateType::IDLE);
    
    // 初始化上下文并开始状态机
    ota::OtaContext ctx(sm);
    ctx.setStorageManager(storage);
    ctx.setEventBus(event_bus);
    
    ctx.logInfo("Starting OTA upgrade process");
    ctx.logInfo("Expected flow: IDLE -> CHECKING -> WAIT_DOWNLOAD_CONFIRM -> DOWNLOADING -> VERIFYING -> WAIT_INSTALL_CONFIRM -> INSTALLING -> DONE");
    
    // Phase 2: 初始化协议管理器和上报服务
    auto protocol_mgr = std::make_shared<ota::ProtocolManager>();
    auto report_svc = std::make_shared<ota::ReportService>(protocol_mgr);
    
    // 初始化协议管理器 (调用 auth/init)
    if (!protocol_mgr->initialize("LSJA32U88MS123456")) {
        std::cout << "\nERROR: Failed to initialize protocol manager" << std::endl;
        return 1;
    }
    
    ctx.setProtocolManager(protocol_mgr);
    ctx.setReportService(report_svc);
    
    // ==================== 创建错误监听器 ====================
    auto error_listener = std::make_shared<ota::ErrorListener>(storage, 
                                                                &ota::utils::Logger::getInstance(),
                                                                report_svc);
    
    // 注册监听器到事件总线
    event_bus->subscribe(error_listener);
    
    // ==================== 注册 onStateChanged 回调（自动上报） ====================
    // ReportService 绑定状态机：每次状态变化自动上报，不会漏报
    ctx.setOnStateChanged([&report_svc](ota::StateType from, ota::StateType to) {
        std::cout << "[STATE_CHANGE] " << ota::stateTypeToString(from) 
                  << " -> " << ota::stateTypeToString(to) << std::endl;
        // Phase 3: 实际 ReportService 调用（此处为占位，HMI集成时填充）
        // report_svc->reportStateChange(from, to);
    });
    
    std::cout << "[INIT] [OK] Protocol manager initialized" << std::endl;
    std::cout << "[INIT] [OK] Error listener registered" << std::endl;
    
    ctx.logInfo("Protocol manager initialized successfully");
    ctx.logInfo("Vehicle ID: " + protocol_mgr->getDeviceId());
    
    // ==================== 触发升级流程 ====================
    std::cout << "\n" << std::string(80, '-') << "\n" << std::endl;
    
    // ==================== 升级触发入口（三种场景，统一收口到 START_UPGRADE） ====================
    //
    // 【场景2】用户手动触发 —— HMI SDK 回调注册（预留，Phase 4 接入）
    //   量产时：HMI SDK 初始化后注册此回调，用户在车机界面点击"立即升级"时触发
    //
    // hmi_sdk->registerUserUpgradeCallback([&ctx]() {
    //     std::cout << "[TRIGGER] User manual upgrade triggered via HMI" << std::endl;
    //     if (ctx.getCurrentState() == ota::StateType::IDLE) {
    //         ctx.postEvent(ota::Event::START_UPGRADE);
    //     }
    // });
    //
    // 【场景3】TSP 推送触发 —— HMI SDK 回调注册（预留，Phase 4 接入）
    //   量产时：TSP 下发升级指令到 HMI，HMI 通过 SDK 回调通知 OTA Master
    //   回调参数携带 taskId / sessionId，填入 ctx 后再触发升级
    //
    // hmi_sdk->registerTspPushCallback([&ctx](const std::string& task_id,
    //                                         const std::string& session_id) {
    //     std::cout << "[TRIGGER] TSP push received - taskId=" << task_id << std::endl;
    //     ctx.setTaskId(task_id);
    //     ctx.setSessionId(session_id);
    //     if (ctx.getCurrentState() == ota::StateType::IDLE) {
    //         ctx.postEvent(ota::Event::START_UPGRADE);
    //     }
    // });

    if (has_saved_state) {
        std::cout << "[MAIN] Restoring OTA state from storage...\n" << std::endl;
        ctx.setCurrentState(saved_snapshot.current_state);
        ctx.setOverallProgress(saved_snapshot.progress);
        ctx.setSessionId(saved_snapshot.session_id);
        std::cout << "[MAIN] [OK] Restored to state: " << static_cast<int>(saved_snapshot.current_state)
                  << " (progress: " << saved_snapshot.progress << "%)\n" << std::endl;
    } else {
        // 【场景1】OTA 程序启动时自动检测（当前 Demo 使用此路径）
        // ⚠️ IdleState::do_action() 不再自发 START_UPGRADE，必须由外部显式触发
        //    这保证了 DONE→AUTO_CLEANUP→IDLE 时不会死循环
        std::cout << "[MAIN] [TRIGGER] Startup auto-trigger: posting START_UPGRADE\n" << std::endl;
        ctx.changeState(std::make_unique<IdleState>());
        ctx.postEvent(ota::Event::START_UPGRADE);
    }
    
    // ==================== 事件处理主循环 ====================
    // 使用 ctx.run() 封装，不再在 main 里手写循环
    // 终止条件：事件队列为空（DONE→AUTO_CLEANUP→IDLE 后队列自然清空）
    std::cout << "[MAIN] Starting event processing (ctx.run())...\n" << std::endl;
    ctx.run(/* max_events= */ 500);
    
    std::cout << "[MAIN] [OK] Event processing complete, final state: " 
              << ctx.getCurrentStateName() << "\n" << std::endl;
    
    std::cout << "\n" << std::string(80, '-') << "\n" << std::endl;
    
    // 最终统计
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "  Framework Test Complete!" << std::endl;
    std::cout << "  Final State: " << ctx.getCurrentStateName() << std::endl;
    std::cout << "  Overall Progress: " << ctx.getOverallProgress() << "%" << std::endl;
    std::cout << "  Error Code: " << static_cast<int>(ctx.getLastErrorCode()) << std::endl;
    std::cout << "  Errors encountered: " << error_listener->getErrorCount() << std::endl;
    std::cout << std::string(80, '=') << "\n" << std::endl;
    
    return 0;
}
