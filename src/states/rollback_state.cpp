// ==================== 回滚状态实现 ====================
// 职责：当升级任务最终失败（前置条件不满足 / USER_CANCEL during INSTALLING）时
//       对已刷写的ECU执行组内回滚，恢复到升级前版本
// 流程图右侧路径实现：
//   1. 搜索同组ECU（按 EcuGroupRule 分组）
//   2. 整车前置条件是否满足？→ 不满足则任务失败（ROLLBACK_FAIL）
//   3. 刷写开始（回滚版本）→ 刷写进度 → 刷写结果
//   4. 刷写成功 → 组内全部刷写？→ 是 → 切换到下一个ECU / 否 → 继续组内
//   5. 刷写失败 → 退出组内回滚（规范§1.7.3）
//   6. 全部组处理完毕 → ROLLBACK_SUCCESS

#include "include/states/rollback_state.h"
#include "include/core/ota_context.h"
#include "include/core/condition_engine.h"
#include "include/utils/time_util.h"
#include "include/core/event_bus.h"
#include "include/models/install_policy.h"
#include <set>

namespace ota {

// ==================== 前置条件检查 helper ====================
static bool checkRollbackPreconditions(OtaContext& ctx, IConditionEngine& cond_engine) {
    ConditionGroup cg;
    cg.name = "rollback_preconditions";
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
    ctx.logError("[ROLLBACK] Vehicle preconditions not met, rollback task failed");
    for (auto c : failed) {
        ctx.logError("  - Failed condition: " + std::string(conditionTypeToString(c)));
    }
    return false;
}

// ==================== 单ECU回滚刷写 helper ====================
static bool rollbackFlashEcu(OtaContext& ctx, const std::string& ecu_id,
                              size_t idx, size_t total) {
    ctx.setSubState(OtaSubState::ROLLBACK_IN_PROGRESS);
    ctx.logInfo("[ROLLBACK] Flash start (rollback version): " + ecu_id +
                " (" + std::to_string(idx + 1) + "/" + std::to_string(total) + ")");

    // 刷写进度
    for (int p = 0; p <= 50; p += 10) {
        utils::TimeUtil::sleep(80);
    }
    ctx.logInfo("[ROLLBACK] Flash progress 50%...");
    for (int p = 50; p <= 90; p += 10) {
        utils::TimeUtil::sleep(80);
    }

    // 刷写结果（mock: 实际接DPC接口）
    bool ok = true;
    ctx.logInfo("[ROLLBACK] Flash result: " + std::string(ok ? "SUCCESS" : "FAIL") +
                " ECU=" + ecu_id);
    return ok;
}

// ====================================================================

void RollbackState::onEntry(OtaContext& ctx) {
    ctx.logInfo("Entering ROLLBACK state");
    ctx.setSubState(OtaSubState::ROLLBACK_IN_PROGRESS);
}

void RollbackState::do_action(OtaContext& ctx) {
    ctx.logWarn("[ROLLBACK::do_action] START - in-group rollback (right branch of flow chart)");

    auto event_bus = ctx.getEventBus();

    auto task = ctx.getUpgradeTask();
    if (!task) {
        ctx.logError("[ROLLBACK] UpgradeTask is null, cannot perform rollback");
        if (event_bus) {
            ErrorEvent ev;
            ev.error_code = 5001;
            ev.error_message = "UpgradeTask is null during rollback";
            ev.source = "ROLLBACK";
            event_bus->publishGenericError(ev);
        }
        return;
    }

    if (task->ecu_list.empty()) {
        ctx.logWarn("[ROLLBACK] ECU list is empty, no rollback needed");
        ctx.postEvent(Event::ROLLBACK_SUCCESS);
        return;
    }

    // ---- 获取分组规则 ----
    auto policy = ctx.getInstallPolicy();
    std::vector<EcuGroupRule> group_rules;
    if (policy) {
        group_rules = policy->getEcuGroupRules();
        ctx.logDebug("[ROLLBACK] groupCount=" + std::to_string(group_rules.size()) +
                     ", rollbackRetry=" + std::to_string(policy->getRollbackRetryCount()));
    }

    auto& cond_engine = *ctx.getConditionEngine();
    std::set<int> processed_group_ids;  // 避免重复处理同组

    ctx.logInfo("[ROLLBACK] Rolling back " + std::to_string(task->ecu_list.size()) + " ECU(s)");

    // ==================== 组内回滚主循环 ====================
    // 每个ECU → 找到其所在组 → 对组内所有成员执行回滚刷写
    for (size_t i = 0; i < task->ecu_list.size(); ++i) {
        const auto& ecu = task->ecu_list[i];
        ctx.logInfo("[ROLLBACK] === ECU " + std::to_string(i + 1) + "/" +
                    std::to_string(task->ecu_list.size()) + ": " + ecu.node_id + " ===");

        // ---- 搜索同组ECU ----
        const EcuGroupRule* target_group = nullptr;
        for (const auto& rule : group_rules) {
            if (processed_group_ids.count(rule.group_id)) continue;
            for (const auto& member : rule.group_ecus) {
                if (member.ecu_request_id == ecu.node_id) {
                    target_group = &rule;
                    break;
                }
            }
            if (target_group) break;
        }

        if (!target_group) {
            // 无分组规则 → 直接回滚此ECU
            ctx.logInfo("[ROLLBACK] No group rules, rolling back directly: " + ecu.node_id);

            // 整车前置条件是否满足？
            if (!checkRollbackPreconditions(ctx, cond_engine)) {
                ctx.postEvent(Event::ROLLBACK_FAIL);
                return;
            }

            if (!rollbackFlashEcu(ctx, ecu.node_id, i, task->ecu_list.size())) {
                ctx.logError("[ROLLBACK] Rollback flash failed, aborting: " + ecu.node_id);
                // 无组则不影响整体，记录并继续
            }
            continue;
        }

        // ---- 对组内所有ECU执行回滚刷写 ----
        processed_group_ids.insert(target_group->group_id);
        ctx.logInfo("[ROLLBACK] Found group group_id=" + std::to_string(target_group->group_id) +
                    ", ECU count=" + std::to_string(target_group->group_ecus.size()));

        size_t group_size = target_group->group_ecus.size();
        for (size_t gi = 0; gi < group_size; ++gi) {
            const auto& member = target_group->group_ecus[gi];
            ctx.logInfo("[ROLLBACK][GROUP] Rolling back ECU " + std::to_string(gi + 1) + "/" +
                        std::to_string(group_size) + ": " + member.ecu_request_id);

            // 整车前置条件是否满足？
            if (!checkRollbackPreconditions(ctx, cond_engine)) {
                ctx.postEvent(Event::ROLLBACK_FAIL);
                return;
            }

            // 刷写（回滚版本）
            bool ok = rollbackFlashEcu(ctx, member.ecu_request_id, gi, group_size);
            if (ok) {
                ctx.logInfo("[ROLLBACK][GROUP] [OK] Rollback success: " + member.ecu_request_id);
                // 组内全部刷写？→ 继续
            } else {
                // 规范§1.7.3：有回滚刷写失败，则退出组内回滚流程
                ctx.logError("[ROLLBACK][GROUP] Rollback flash failed, aborting in-group rollback: " +
                             member.ecu_request_id);
                break;  // 退出该组循环，继续处理下一个ECU/组
            }
        }

        ctx.logInfo("[ROLLBACK] In-group rollback done, group_id=" +
                    std::to_string(target_group->group_id));
        // 切换到下一个ECU（继续主循环）
    }

    ctx.logInfo("[ROLLBACK] Rollback complete!");
    ctx.logDebug("[ROLLBACK::do_action] END - Publishing ROLLBACK_SUCCESS event");
    ctx.postEvent(Event::ROLLBACK_SUCCESS);
}

void RollbackState::handleEvent(OtaContext& ctx, Event event) {
    if (event == Event::USER_CANCEL) {
        ctx.logInfo("ROLLBACK: received USER_CANCEL (cannot cancel rollback, continuing)");
    }
}

void RollbackState::onExit(OtaContext& ctx) {
    ctx.logInfo("Exiting ROLLBACK state");
}

} // namespace ota
