// ==================== 安装状态实现 ====================
// 职责：将固件刷写到各ECU，执行升级流程
// 流程图实现（升级流程图左侧主路径）：
//   1. 统计并排序待刷写ECU（按 upgrade_priority）
//   2. 升级包已在 VERIFYING 完成验签解密
//   3. 每个ECU刷写前检查整车前置条件是否改变
//      - 条件变化 → INSTALL_FATAL_FAIL → ROLLBACK
//   4. 刷写失败按云端配置次数重试
//   5. 超过重试次数 → 进行组内回滚（流程图右侧）
//   6. 组内回滚完毕 → 继续下一个ECU
//   7. 全部ECU处理完毕 → 统计升级结果 → INSTALL_SUCCESS

#include "include/states/installing_state.h"
#include "include/core/ota_context.h"
#include "include/core/policy_engine.h"
#include "include/core/condition_engine.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"
#include "include/models/install_policy.h"
#include <algorithm>
#include <map>

namespace ota {

// ==================== 前置条件检查 helper ====================
// 检查整车前置条件是否满足（刷写前调用）
static bool checkInstallPreconditions(OtaContext& ctx, IConditionEngine& cond_engine,
                                      const std::string& phase_tag) {
    ConditionGroup cg;
    cg.name = "install_preconditions";
    cg.required_conditions = {
        ConditionType::VEHICLE_SPEED,
        ConditionType::GEAR_POSITION,
        ConditionType::SOC_LEVEL,
        ConditionType::IGNITION_STATUS,
    };
    if (cond_engine.evaluate(cg)) {
        return true;
    }
    auto failed = cond_engine.getFailedConditions(cg);
    ctx.logError("[" + phase_tag + "] Vehicle preconditions not met, install task failed");
    for (auto c : failed) {
        ctx.logError("  - Failed condition: " + std::string(conditionTypeToString(c)));
    }
    return false;
}

// ==================== 单ECU刷写 helper ====================
// 模拟调用DPC接口刷写一个ECU，返回是否成功
// 实际量产中替换为真实DPC调用
static bool flashSingleEcu(OtaContext& ctx, const std::string& ecu_id,
                            size_t ecu_index, size_t ecu_total,
                            bool is_rollback_version = false) {
    const std::string tag = is_rollback_version ? "[ROLLBACK_FLASH]" : "[FLASH]";
    ctx.setSubState(OtaSubState::TRANSFER_IN_PROGRESS);
    ctx.logInfo("[INSTALLING]" + tag + " Flash start: " + ecu_id +
                " (" + std::to_string(ecu_index + 1) + "/" + std::to_string(ecu_total) + ")" +
                (is_rollback_version ? " (rollback version)" : ""));

    // 刷写进度上报 (模拟)
    for (int p = 0; p <= 50; p += 10) {
        int base = (int)(ecu_index * 60 / ecu_total);
        ctx.setInstallProgress(base + p * 3 / 10);
        ctx.setOverallProgress(70 + ctx.getInstallProgress() * 28 / 100);
        utils::TimeUtil::sleep(80);
    }
    ctx.setSubState(OtaSubState::ECU_FLASHING);
    ctx.logInfo("[INSTALLING]" + tag + " Flash progress 50% -> 90%...");
    for (int p = 50; p <= 90; p += 10) {
        ctx.setInstallProgress((int)(ecu_index * 60 / ecu_total) + p * 3 / 10);
        utils::TimeUtil::sleep(80);
    }

    // 刷写结果（mock: 实际接DPC接口）
    bool ok = true;
    ctx.logInfo("[INSTALLING]" + tag + " Flash result: " +
                std::string(ok ? "SUCCESS" : "FAIL") + " ECU=" + ecu_id);
    return ok;
}

// ==================== 组内回滚 helper（流程图右侧） ====================
// 对 failed_ecu_id 所在组的所有成员执行回滚刷写
// 返回 false 仅当前置条件不满足（需触发 INSTALL_FATAL_FAIL）
static bool doGroupRollback(OtaContext& ctx, const std::string& failed_ecu_id,
                             const std::vector<EcuGroupRule>& group_rules,
                             IConditionEngine& cond_engine) {
    ctx.logWarn("[INSTALLING][GROUP_ROLLBACK] Performing in-group rollback, failed ECU: " + failed_ecu_id);

    // 搜索同组ECU
    const EcuGroupRule* target_group = nullptr;
    for (const auto& rule : group_rules) {
        for (const auto& member : rule.group_ecus) {
            if (member.ecu_request_id == failed_ecu_id) {
                target_group = &rule;
                break;
            }
        }
        if (target_group) break;
    }

    if (!target_group) {
        ctx.logWarn("[INSTALLING][GROUP_ROLLBACK] ECU group not found, skipping in-group rollback: " + failed_ecu_id);
        return true;
    }

    ctx.logInfo("[INSTALLING][GROUP_ROLLBACK] Found group group_id=" +
                std::to_string(target_group->group_id) +
                ", ECU count=" + std::to_string(target_group->group_ecus.size()));

    size_t group_size = target_group->group_ecus.size();
    for (size_t gi = 0; gi < group_size; ++gi) {
        const auto& member = target_group->group_ecus[gi];
        ctx.logInfo("[INSTALLING][GROUP_ROLLBACK] Rolling back ECU " +
                    std::to_string(gi + 1) + "/" + std::to_string(group_size) +
                    ": " + member.ecu_request_id);

        // 整车前置条件是否满足？
        if (!checkInstallPreconditions(ctx, cond_engine, "GROUP_ROLLBACK")) {
            return false;  // 条件不满足 → 任务失败
        }

        // 刷写（回滚版本）
        bool ok = flashSingleEcu(ctx, member.ecu_request_id, gi, group_size, /*is_rollback=*/true);
        if (ok) {
            ctx.logInfo("[INSTALLING][GROUP_ROLLBACK] [OK] Rollback success: " + member.ecu_request_id);
        } else {
            // 规范§1.7.3：有回滚刷写失败，退出组内回滚流程
            ctx.logError("[INSTALLING][GROUP_ROLLBACK] Rollback flash failed, aborting in-group rollback: " +
                         member.ecu_request_id);
            break;
        }
    }

    ctx.logInfo("[INSTALLING][GROUP_ROLLBACK] In-group rollback done, group_id=" +
                std::to_string(target_group->group_id));
    return true;
}

// ====================================================================

void InstallingState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering INSTALLING state");
    ctx.setInstallProgress(0);
    ctx.setSubState(OtaSubState::ENTER_OTA_MODE);
}

void InstallingState::do_action(OtaContext& ctx) {
    ctx.logInfo("[INSTALLING::do_action] START");

    auto event_bus = ctx.getEventBus();

    // ---- 获取安装策略 ----
    auto policy = ctx.getInstallPolicy();
    int max_retries = 3;  // 默认重试次数（规范示例值）
    std::vector<EcuGroupRule> group_rules;
    if (policy) {
        max_retries = policy->getInstallRetryCount();
        group_rules = policy->getEcuGroupRules();
        ctx.logDebug("[INSTALLING] InstallPolicy: installRetry=" + std::to_string(max_retries) +
                     ", rollbackRetry=" + std::to_string(policy->getRollbackRetryCount()) +
                     ", groupCount=" + std::to_string(group_rules.size()));
    } else {
        ctx.logWarn("[INSTALLING] No InstallPolicy found, using defaults (retry=3)");
    }

    auto task = ctx.getUpgradeTask();
    if (!task) {
        ctx.logError("[INSTALLING] Task is null!");
        if (event_bus) {
            InstallErrorEvent ev;
            ev.error_code = 3001;
            ev.error_message = "UpgradeTask is null, cannot install";
            ev.source = "INSTALLING";
            event_bus->publishInstallError(ev);
        }
        return;
    }

    // ==================== 1. 统计并排序待刷写ECU ====================
    // 按 EcuGroupMember::upgrade_priority（格式"0xABCDEF"，数值小的优先）
    auto ecu_list = task->ecu_list;  // 拷贝，不影响原始数据
    if (!group_rules.empty()) {
        std::map<std::string, uint32_t> pri_map;
        for (const auto& rule : group_rules) {
            for (const auto& member : rule.group_ecus) {
                uint32_t pri = 0xFFFFFFFF;
                try { pri = (uint32_t)std::stoul(member.upgrade_priority, nullptr, 16); } catch (...) {}
                pri_map[member.ecu_request_id] = pri;
            }
        }
        std::sort(ecu_list.begin(), ecu_list.end(),
                  [&](const ECUId& a, const ECUId& b) {
                      auto pa = pri_map.count(a.node_id) ? pri_map.at(a.node_id) : 0xFFFFFFFFu;
                      auto pb = pri_map.count(b.node_id) ? pri_map.at(b.node_id) : 0xFFFFFFFFu;
                      return pa < pb;
                  });
        ctx.logInfo("[INSTALLING] ECU sort done: total " + std::to_string(ecu_list.size()) + " ECU(s)");
        for (size_t i = 0; i < ecu_list.size(); ++i) {
            ctx.logDebug("  [" + std::to_string(i + 1) + "] " + ecu_list[i].node_id +
                         " (priority=" + std::to_string(pri_map.count(ecu_list[i].node_id) ?
                             pri_map.at(ecu_list[i].node_id) : 0xFFFFFFFF) + ")");
        }
    } else {
        ctx.logInfo("[INSTALLING] No group rules, using default ECU order, total " +
                    std::to_string(ecu_list.size()) + " ECU(s)");
    }

    if (ecu_list.empty()) {
        ctx.logWarn("[INSTALLING] ECU list is empty");
        if (event_bus) {
            InstallErrorEvent ev;
            ev.error_code = 3002;
            ev.error_message = "ECU list is empty, nothing to install";
            ev.source = "INSTALLING";
            event_bus->publishInstallError(ev);
        }
        return;
    }

    // 进入OTA模式
    ctx.setSubState(OtaSubState::ENTER_OTA_MODE);
    ctx.logInfo("[INSTALLING] SubState: Entering OTA mode...");
    utils::TimeUtil::sleep(200);
    ctx.logDebug("[INSTALLING] [OK] Entered OTA mode");

    auto& cond_engine = *ctx.getConditionEngine();
    bool overall_has_failure = false;
    // ==================== 3. 逐ECU刷写主循环 ====================
    for (size_t i = 0; i < ecu_list.size(); ++i) {
        const auto& ecu = ecu_list[i];
        ctx.logInfo("[INSTALLING] ===== ECU " + std::to_string(i + 1) + "/" +
                    std::to_string(ecu_list.size()) + ": " + ecu.node_id + " =====");

        // ---- 整车前置条件是否改变（每个ECU刷写前检查）----
        if (!checkInstallPreconditions(ctx, cond_engine, "INSTALLING")) {
            // 本次任务升级失败，刷写结束 → ROLLBACK
            ctx.postEvent(Event::INSTALL_FATAL_FAIL);
            return;
        }
        ctx.logDebug("[INSTALLING] Preconditions met, starting flash: " + ecu.node_id);

        // ---- 刷写重试循环（按云端配置重试次数）----
        bool ecu_flash_success = false;
        for (int attempt = 0; attempt <= max_retries; ++attempt) {
            if (attempt > 0) {
                ctx.logInfo("[INSTALLING] Flash retry (" + std::to_string(attempt) + "/" +
                            std::to_string(max_retries) + ") ECU: " + ecu.node_id);
                utils::TimeUtil::sleep(500);
            }

            bool ok = flashSingleEcu(ctx, ecu.node_id, i, ecu_list.size());
            if (ok) {
                ctx.setSubState(OtaSubState::ECU_ACTIVATING);
                ctx.logInfo("[INSTALLING] ECU activating: " + ecu.node_id);
                utils::TimeUtil::sleep(200);
                ctx.logInfo("[INSTALLING] [OK] Flash success: " + ecu.node_id);
                ecu_flash_success = true;
                break;
            }

            ctx.logWarn("[INSTALLING] Flash failed (attempt=" + std::to_string(attempt + 1) +
                        "/" + std::to_string(max_retries + 1) + ") ECU=" + ecu.node_id);
        }

        if (!ecu_flash_success) {
            // ---- 超过重试次数 → 进行组内回滚（流程图右侧）----
            ctx.logWarn("[INSTALLING] ECU flash failed (max retries=" +
                        std::to_string(max_retries) + " exceeded), running in-group rollback: " + ecu.node_id);
            overall_has_failure = true;

            bool cond_ok = doGroupRollback(ctx, ecu.node_id, group_rules, cond_engine);
            if (!cond_ok) {
                // 组内回滚时前置条件不满足 → 本次任务升级失败
                ctx.postEvent(Event::INSTALL_FATAL_FAIL);
                return;
            }
            ctx.logInfo("[INSTALLING] In-group rollback done, continuing to next ECU");
        }
    }  // end for each ECU

    // ==================== 4. 统计升级结果 ====================
    ctx.setOverallProgress(100);
    ctx.setInstallProgress(100);
    if (overall_has_failure) {
        ctx.logWarn("[INSTALLING] Flash done - some ECUs failed (in-group rollback executed)");
    } else {
        ctx.logInfo("[INSTALLING] Flash done - all ECUs flashed successfully");
    }
    ctx.logInfo("Installation complete!");
    ctx.resetInstallRetryCount();
    ctx.logDebug("[INSTALLING::do_action] END - Publishing INSTALL_SUCCESS event");
    ctx.postEvent(Event::INSTALL_SUCCESS);
}

void InstallingState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::USER_CANCEL) {
        ctx.logInfo("INSTALLING: received USER_CANCEL, publishing INSTALL_FATAL_FAIL");
        ctx.postEvent(Event::INSTALL_FATAL_FAIL);
    }
}

void InstallingState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting INSTALLING state");
}

} // namespace ota
