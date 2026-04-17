#include <iostream>
#include <memory>
#include "core/state_machine.h"
#include "data_structures/upgrade_task.h"
#include "data_structures/download_task.h"
#include "states/idle_state.h"
#include "states/checking_state.h"
#include "states/downloading_state.h"
#include "states/verifying_state.h"
#include "states/installing_state.h"
#include "states/done_state.h"
#include "states/error_state.h"
#include "states/rollback_state.h"

using namespace ota;

int main() {
    std::cout << "\n========================================\n";
    std::cout << "  OTA Master - Step 1: Framework Test\n";
    std::cout << "========================================\n\n";

    // Step 1: Build state transition table
    std::cout << "[1] Building state transition table...\n";
    StateMachine sm;
    // Define all valid transitions
    sm.add(StateType::IDLE, Event::CLOUD_TASK, StateType::CHECKING);
    sm.add(StateType::CHECKING, Event::PRECHECK_SUCCESS, StateType::DOWNLOADING);
    sm.add(StateType::CHECKING, Event::PRECHECK_FAIL, StateType::IDLE);
    sm.add(StateType::DOWNLOADING, Event::DOWNLOAD_SUCCESS, StateType::VERIFYING);
    sm.add(StateType::DOWNLOADING, Event::DOWNLOAD_FAIL, StateType::IDLE);
    sm.add(StateType::VERIFYING, Event::VERIFY_SUCCESS, StateType::INSTALLING);
    sm.add(StateType::VERIFYING, Event::VERIFY_FAIL, StateType::IDLE);
    sm.add(StateType::INSTALLING, Event::INSTALL_SUCCESS, StateType::DONE);
    sm.add(StateType::INSTALLING, Event::INSTALL_FAIL, StateType::ERROR);
    sm.add(StateType::ERROR, Event::RETRY, StateType::CHECKING);
    sm.add(StateType::ERROR, Event::USER_CANCEL, StateType::IDLE);
    sm.add(StateType::ROLLBACK, Event::ROLLBACK_SUCCESS, StateType::DONE);
    sm.add(StateType::ROLLBACK, Event::ROLLBACK_FAIL, StateType::ERROR);
    std::cout << "  OK: State transition table created\n\n";

    // Step 2: Initialize OTA Context
    std::cout << "[2] Initializing OTA Context...\n";
    OtaContext ctx(sm);
    ctx.changeState(std::make_unique<IdleState>());
    std::cout << "  OK: OTA Context initialized\n\n";

    // Step 3: Create upgrade task
    std::cout << "[3] Creating upgrade task...\n";
    auto upgrade_task = std::make_unique<UpgradeTask>();
    upgrade_task->task_id = "TASK_20240417_001";
    upgrade_task->target_version = "v2.0.1";
    upgrade_task->vin = "LRWXE7FJ7M2015789";
    upgrade_task->package_size = 102400;
    upgrade_task->package_hash = "abc123def456ghi789";
    
    ECUId ecu1{"TCU", 0x01, "v1.0.0"};
    ECUId ecu2{"MCU", 0x02, "v1.0.0"};
    upgrade_task->ecu_list.push_back(ecu1);
    upgrade_task->ecu_list.push_back(ecu2);
    
    ctx.setUpgradeTask(std::move(upgrade_task));
    std::cout << "  OK: Upgrade task created\n    " 
              << ctx.getUpgradeTask()->toString() << "\n\n";

    // Step 4: Execute upgrade flow simulation
    std::cout << "[4] Executing upgrade flow simulation...\n\n";
    std::cout << "========== UPGRADE START ==========\n";
    
    // Simulate state transitions
    ctx.postEvent(Event::CLOUD_TASK);
    ctx.postEvent(Event::PRECHECK_SUCCESS);
    ctx.postEvent(Event::DOWNLOAD_SUCCESS);
    ctx.postEvent(Event::VERIFY_SUCCESS);
    ctx.postEvent(Event::INSTALL_SUCCESS);
    
    std::cout << "========== UPGRADE COMPLETE ==========\n\n";

    // Step 5: Test data structures
    std::cout << "[5] Testing data structures...\n";
    auto download_task = std::make_unique<DownloadTask>();
    download_task->task_id = "DL_001";
    download_task->ecu_id = "TCU";
    download_task->file_size = 102400;
    download_task->url = "https://cloud.example.com/firmware/tcu_v2.0.1.bin";
    download_task->local_path = "/data/otamaster/cache/tcu_v2.0.1.bin";
    download_task->file_hash = "sha256:abc123...";
    
    std::cout << "  " << download_task->toString() << "\n\n";

    // Final result
    std::cout << "========================================\n";
    std::cout << "  OK: Step 1 Test Complete - Framework OK\n";
    std::cout << "========================================\n";

    return 0;
}
