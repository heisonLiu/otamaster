// ==================== 检查状态实现 ====================
// 职责：预检查升级任务，从云端获取升级信息
// 流程：CHECKING → (检查成功) → DOWNLOADING 或 (检查失败) → ERROR
// 日志：记录任务ID、策略、ECU列表等检查结果

#include "include/core/ota_context.h"
#include "include/states/checking_state.h"
#include "include/utils/time_util.h"
#include "include/services/mock/mock_cloud_gateway.h"
#include "include/dto/mapper/versioned_mapper.h"
#include <memory>

namespace ota {

void CheckingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering CHECKING state");
}

void CheckingState::do_action(OtaContext& ctx) {
    ctx.logInfo("[CHECKING::do_action] START - Calling MockCloudGateway...");
    
    // Step 1: Call MockCloudGateway to get CheckUpgradeResponse (DTO)
    MockCloudGateway gateway;
    CheckUpgradeRequest request;
    
    ctx.logDebug("[CHECKING::do_action] Creating CheckUpgradeRequest");
    request.setCommandId(1);
    request.setConfigVersion("v1.0.0");
    request.setVehicleDisplayVersion("v1.0.0");
    
    ctx.logDebug("[CHECKING::do_action] Calling gateway.checkUpgrade()");
    auto response = gateway.checkUpgrade(request);
    ctx.logDebug("[CHECKING::do_action] Got response - SessionId: " + response->getSessionId());
    
    // Step 2: Call Mapper to parse DTO
    ctx.logDebug("[CHECKING::do_action] Getting mapper");
    auto mapper = VersionedMapper::GetMapper("");
    
    ctx.logDebug("[CHECKING::do_action] Parsing UpgradeStrategy...");
    auto upgrade_strategy = mapper->parseUpgradeStrategy(*response);
    ctx.setUpgradeStrategy(upgrade_strategy);
    
    ctx.logDebug("[CHECKING::do_action] Parsing DownloadPolicy...");
    auto download_policy = mapper->parseDownloadPolicy(*response);
    ctx.setDownloadPolicy(download_policy);
    
    ctx.logDebug("[CHECKING::do_action] Parsing InstallPolicy...");
    auto install_policy = mapper->parseInstallPolicy(*response);
    ctx.setInstallPolicy(install_policy);
    
    ctx.logDebug("[CHECKING::do_action] Parsing DisplayPolicy...");
    auto display_policy = mapper->parseDisplayPolicy(*response);
    ctx.setDisplayPolicy(display_policy);
    
    // Step 3: Create UpgradeTask and store in context
    ctx.logDebug("[CHECKING::do_action] Creating UpgradeTask from response");
    auto task = std::make_unique<UpgradeTask>();
    task->task_id = std::to_string(response->getTaskId());
    
    // 添加 ECU 到列表
    ECUId ecu;
    ecu.node_id = "MCU";
    ecu.address = 0x74;
    ecu.version = "v1.0.0";
    task->ecu_list.push_back(ecu);
    
    ctx.setUpgradeTask(std::move(task));
    ctx.logInfo("Upgrade found! TaskId=" + std::to_string(response->getTaskId()) + " SessionId=" + response->getSessionId());
    utils::TimeUtil::sleep(300);
    ctx.logDebug("[CHECKING::do_action] END - Transitioning to PRECHECK_SUCCESS");
    ctx.transitionTo(Event::PRECHECK_SUCCESS);
}

void CheckingState::handleEvent(OtaContext& ctx, Event event) {
    if(event == Event::PRECHECK_SUCCESS) ctx.transitionTo(Event::DOWNLOAD_START);
}

void CheckingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting CHECKING state");
}

} // namespace ota

