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
#include "include/states/idle_state.h"
#include "include/states/checking_state.h"
#include "include/states/downloading_state.h"
#include "include/states/verifying_state.h"
#include "include/states/installing_state.h"
#include "include/states/rollback_state.h"
#include "include/states/error_state.h"
#include "include/states/done_state.h"
#include "include/utils/logger.h"
#include "include/utils/time_util.h"
#include "include/enums/error_code.h"
#include "include/models/task.h"

using namespace ota;
std::unique_ptr<IState> StateMachine::createState(StateType type) const {
    switch(type) {
        case StateType::IDLE:
            return std::make_unique<IdleState>();
        case StateType::CHECKING:
            return std::make_unique<CheckingState>();
        case StateType::DOWNLOADING:
            return std::make_unique<DownloadingState>();
        case StateType::VERIFYING:
            return std::make_unique<VerifyingState>();
        case StateType::INSTALLING:
            return std::make_unique<InstallingState>();
        case StateType::ROLLBACK:
            return std::make_unique<RollbackState>();
        case StateType::ERROR:
            return std::make_unique<ErrorState>();
        case StateType::DONE:
            return std::make_unique<DoneState>();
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
    std::cout << "  OTA Master - Phase 1 Framework Demo" << std::endl;
    std::cout << "  State Machine: 8 states, complete flow" << std::endl;
    std::cout << std::string(80, '=') << "\n" << std::endl;
    
    // 设置日志
    ota::utils::Logger::getInstance().setLevel(ota::utils::Logger::DEBUG);
    
    // 建立状态转移表
    ota::StateMachine sm;
    sm.add(ota::StateType::IDLE, ota::Event::PRECHECK_START, ota::StateType::CHECKING);
    sm.add(ota::StateType::CHECKING, ota::Event::PRECHECK_SUCCESS, ota::StateType::DOWNLOADING);
    sm.add(ota::StateType::CHECKING, ota::Event::PRECHECK_FAIL, ota::StateType::ERROR);
    sm.add(ota::StateType::DOWNLOADING, ota::Event::DOWNLOAD_SUCCESS, ota::StateType::VERIFYING);
    sm.add(ota::StateType::DOWNLOADING, ota::Event::DOWNLOAD_FAIL, ota::StateType::ROLLBACK);
    sm.add(ota::StateType::VERIFYING, ota::Event::VERIFY_SUCCESS, ota::StateType::INSTALLING);
    sm.add(ota::StateType::VERIFYING, ota::Event::VERIFY_FAIL, ota::StateType::ROLLBACK);
    sm.add(ota::StateType::INSTALLING, ota::Event::INSTALL_SUCCESS, ota::StateType::DONE);
    sm.add(ota::StateType::INSTALLING, ota::Event::INSTALL_FAIL, ota::StateType::ROLLBACK);
    sm.add(ota::StateType::ROLLBACK, ota::Event::ROLLBACK_SUCCESS, ota::StateType::DONE);
    sm.add(ota::StateType::ROLLBACK, ota::Event::ROLLBACK_FAIL, ota::StateType::ERROR);
    sm.add(ota::StateType::ERROR, ota::Event::RETRY, ota::StateType::IDLE);
    sm.add(ota::StateType::ERROR, ota::Event::USER_CANCEL, ota::StateType::DONE);
    
    // 初始化上下文并开始状态机
    ota::OtaContext ctx(sm);
    ctx.logInfo("Starting OTA upgrade process");
    ctx.logInfo("Expected flow: IDLE -> CHECKING -> DOWNLOADING -> VERIFYING -> INSTALLING -> DONE");
    
    // 触发升级流程
    std::cout << "\n" << std::string(80, '-') << "\n" << std::endl;
    ctx.postEvent(ota::Event::PRECHECK_START);
    std::cout << "\n" << std::string(80, '-') << "\n" << std::endl;
    
    // 最终统计
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "  Framework Test Complete!" << std::endl;
    std::cout << "  Final State: " << ctx.getCurrentStateName() << std::endl;
    std::cout << "  Overall Progress: " << ctx.getOverallProgress() << "%" << std::endl;
    std::cout << "  Error Code: " << static_cast<int>(ctx.getLastErrorCode()) << std::endl;
    std::cout << std::string(80, '=') << "\n" << std::endl;
    
    return 0;
}
