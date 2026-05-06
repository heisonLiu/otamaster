#include "include/protocol/protocol_manager.h"
#include "include/utils/json.hpp"
#include <sstream>
#include <iostream>

using json = nlohmann::json;

namespace ota {

ProtocolManager::ProtocolManager()
    : http_client_(std::make_unique<HttpClient>()),
      initialized_(false) {}

ProtocolManager::~ProtocolManager() = default;

bool ProtocolManager::initialize(const std::string& vin) {
    vin_ = vin;
    
    // Initialize HTTP client
    std::string base_url = "https://api.example.com";  // Placeholder
    if (!http_client_->initialize(base_url)) {
        std::cout << "[PROTOCOL] ERROR: Failed to init HTTP client" << std::endl;
        return false;
    }

    // Call auth/init
    AuthInitRequest auth_req;
    auth_req.vin = vin;
    auth_req.diag_channel_type = 1;
    auth_req.timestamp = 1705824000;

    AuthInitResponse auth_resp;
    if (!authInit(auth_req, auth_resp)) {
        std::cout << "[PROTOCOL] ERROR: auth/init failed" << std::endl;
        return false;
    }

    if (auth_resp.code != 20000) {
        std::cout << "[PROTOCOL] ERROR: auth/init returned code " << auth_resp.code << std::endl;
        return false;
    }

    device_id_ = auth_resp.device_id;
    sign_key_ = auth_resp.sign_key;
    initialized_ = true;

    std::cout << "[PROTOCOL] Initialized successfully" << std::endl;

    return true;
}

bool ProtocolManager::authInit(
    const AuthInitRequest& request,
    AuthInitResponse& response) {
    
    std::cout << "[PROTOCOL] Calling auth/init" << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"vin\":\"" << request.vin << "\","
        << "\"diagChannelType\":" << request.diag_channel_type << ","
        << "\"timestamp\":" << request.timestamp
        << "}";
    
    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post("/vehicle-api/v2/auth/init", request_json, http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    response.code = http_resp.code;

    if (response.code == 20000) {
        try {
            auto j = json::parse(http_resp.body);
            const auto& data = j.at("data");
            response.device_id  = data.at("deviceId").get<std::string>();
            response.sign_key   = data.at("signKey").get<std::string>();
            response.model_code = data.at("modelCode").get<std::string>();
        } catch (const json::exception& e) {
            std::cout << "[PROTOCOL] ERROR: auth/init JSON parse failed: " << e.what() << std::endl;
            return false;
        }
    }

    return true;
}

bool ProtocolManager::configFetch(std::string& config_json) {
    std::cout << "[PROTOCOL] Calling config/fetch" << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"timestamp\":1705824000"
        << "}";

    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post(
        std::string("/vehicle-api/v2/") + device_id_ + "/config/fetch",
        request_json,
        http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    if (http_resp.code != 20000) {
        std::cout << "[PROTOCOL] ERROR: config/fetch failed with code " << http_resp.code << std::endl;
        return false;
    }

    config_json = http_resp.body;
    return true;
}

bool ProtocolManager::checkUpgrade(
    const CheckUpgradeRequest& request,
    CheckUpgradeResponse& response) {
    
    std::cout << "[PROTOCOL] Calling upgrade/check" << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"commandId\":" << request.command_id << ","
        << "\"configVersion\":\"" << request.config_version << "\","
        << "\"vehicleDisplayVersion\":\"" << request.vehicle_display_version << "\","
        << "\"ecuList\":" << request.ecu_list << ","
        << "\"timestamp\":" << request.timestamp
        << "}";

    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post(
        std::string("/vehicle-api/v2/") + device_id_ + "/upgrade/check",
        request_json,
        http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    response.setCode(http_resp.code);

    if (http_resp.code == 20000 || http_resp.code == 20001) {
        try {
            auto j = json::parse(http_resp.body);
            const auto& data = j.at("data");

            // ── 顶层字段 ──────────────────────────────────────────────
            response.setSessionId(data.at("sessionId").get<std::string>());
            response.setTaskId(data.at("taskId").get<long long>());
            response.setStrategyId(data.at("strategyId").get<long long>());
            response.setUpgradeMode(data.at("upgradeMode").get<int>());
            response.setBaselineVersion(data.at("baselineVersion").get<std::string>());
            session_id_  = response.getSessionId();
            task_id_     = response.getTaskId();
            strategy_id_ = response.getStrategyId();

            // ── Upgrade Strategy ──────────────────────────────────────
            auto upgrade_strategy = std::make_shared<UpgradeStrategy>();
            const auto& us = data.at("upgradeStrategy");
            upgrade_strategy->setValidateSourceVersion(us.at("validateSourceVersion").get<int>());
            upgrade_strategy->setAutoDownload(us.at("autoDownload").get<int>());
            upgrade_strategy->setControlHighVoltage(us.at("controlHighVoltage").get<int>());
            upgrade_strategy->setControlPowerOn(us.at("controlPowerOn").get<int>());
            upgrade_strategy->setEnterOtaMode(us.at("enterOtaMode").get<int>());
            upgrade_strategy->setAutoInstall(us.at("autoInstall").get<int>());
            upgrade_strategy->setValidateTargetVersion(us.at("validateTargetVersion").get<int>());
            upgrade_strategy->setApkSelfUpgrade(us.at("apkSelfUpgrade").get<int>());
            response.setUpgradeStrategy(upgrade_strategy);

            // ── Download Policy ───────────────────────────────────────
            auto download_policy = std::make_shared<DownloadPolicy>();
            const auto& dp = data.at("downloadPolicy");
            download_policy->setDownloadNetworkType(dp.at("downloadNetworkType").get<int>());
            download_policy->setDownloadTimeoutSeconds(dp.at("downloadTimeoutSeconds").get<int>());
            // preDownloadConditions
            if (dp.contains("preDownloadConditions") && dp.at("preDownloadConditions").is_array()) {
                for (const auto& cg_json : dp.at("preDownloadConditions")) {
                    InstallConditionGroup cg;
                    cg.mode = cg_json.at("mode").get<int>();
                    for (const auto& rule_json : cg_json.at("rules")) {
                        ConditionRule cr;
                        cr.source_code   = rule_json.at("sourceCode").get<std::string>();
                        cr.signal_id     = rule_json.at("signalId").get<std::string>();
                        cr.signal_name   = rule_json.at("signalName").get<std::string>();
                        cr.relation_type = rule_json.at("relationType").get<int>();
                        for (const auto& expr_json : rule_json.at("expressions")) {
                            Expression expr;
                            expr.operator_type = expr_json.at("operatorType").get<int>();
                            expr.data_type     = expr_json.at("dataType").get<int>();
                            expr.data_length   = expr_json.at("dataLength").get<int>();
                            expr.value         = expr_json.at("value").get<std::string>();
                            expr.relation_type = expr_json.at("relationType").get<int>();
                            cr.expressions.push_back(expr);
                        }
                        cg.rules.push_back(cr);
                    }
                    download_policy->addPreDownloadCondition(cg);
                }
            }
            // downloadEcuList
            for (const auto& ecu_json : dp.at("downloadEcuList")) {
                DownloadEcuItem ecu;
                ecu.ecu_request_id   = ecu_json.at("ecuRequestId").get<std::string>();
                ecu.ecu_sw_module_id = ecu_json.at("ecuSwModuleId").get<std::string>();
                const auto& dst      = ecu_json.at("dstPkg");
                ecu.dst_pkg.pkg_type = dst.at("pkgType").get<int>();
                if (!dst.at("targetVersion").is_null())
                    ecu.dst_pkg.target_version = dst.at("targetVersion").get<std::string>();
                if (!dst.at("sourceVersion").is_null())
                    ecu.dst_pkg.source_version = dst.at("sourceVersion").get<std::string>();
                const auto& pf = dst.at("pkgFile");
                ecu.dst_pkg.pkg_file.setName(pf.at("name").get<std::string>());
                ecu.dst_pkg.pkg_file.setDownloadUrl(pf.at("downloadUrl").get<std::string>());
                ecu.dst_pkg.pkg_file.setHashValue(pf.at("hashValue").get<std::string>());
                ecu.dst_pkg.pkg_file.setByteSize(pf.at("byteSize").get<int64_t>());
                ecu.dst_pkg.pkg_file.setAssemblyMode(pf.at("assemblyMode").get<int>());
                if (pf.contains("integrityPolicy") && pf.at("integrityPolicy").is_object()) {
                    const auto& ip_json = pf.at("integrityPolicy");
                    IntegrityPolicy ip_obj;
                    ip_obj.encryptedFlag = ip_json.at("encryptedFlag").get<int>();
                    if (!ip_json.at("sourceDigest").is_null())
                        ip_obj.sourceDigest = ip_json.at("sourceDigest").get<std::string>();
                    if (!ip_json.at("sourceSize").is_null())
                        ip_obj.sourceSize = ip_json.at("sourceSize").get<int64_t>();
                    if (!ip_json.at("decryptionKey").is_null())
                        ip_obj.decryptionKey = ip_json.at("decryptionKey").get<std::string>();
                    if (!ip_json.at("chunkDecryptLen").is_null())
                        ip_obj.chunkDecryptLen = ip_json.at("chunkDecryptLen").get<int64_t>();
                    for (const auto& seg_json : ip_json.at("segments")) {
                        FileSegment seg;
                        seg.segmentSize = seg_json.at("segmentSize").get<int64_t>();
                        seg.segmentType = seg_json.at("segmentType").get<int>();
                        seg.checksumInfo.digestAlg = seg_json.at("checksumInfo").at("digestAlg").get<int>();
                        seg.checksumInfo.digestHex = seg_json.at("checksumInfo").at("digestHex").get<std::string>();
                        if (seg_json.contains("segmentName") && !seg_json.at("segmentName").is_null())
                            seg.segmentName = seg_json.at("segmentName").get<std::string>();
                        ip_obj.segments.push_back(seg);
                    }
                    ecu.dst_pkg.pkg_file.setIntegrityPolicy(ip_obj);
                }
                if (ecu_json.contains("srcPkg") && !ecu_json.at("srcPkg").is_null()) {
                    ecu.has_src_pkg = true;
                    const auto& src = ecu_json.at("srcPkg");
                    ecu.src_pkg.pkg_type = src.at("pkgType").get<int>();
                    if (!src.at("targetVersion").is_null())
                        ecu.src_pkg.target_version = src.at("targetVersion").get<std::string>();
                    if (!src.at("sourceVersion").is_null())
                        ecu.src_pkg.source_version = src.at("sourceVersion").get<std::string>();
                    const auto& spf = src.at("pkgFile");
                    ecu.src_pkg.pkg_file.setName(spf.at("name").get<std::string>());
                    ecu.src_pkg.pkg_file.setDownloadUrl(spf.at("downloadUrl").get<std::string>());
                    ecu.src_pkg.pkg_file.setHashValue(spf.at("hashValue").get<std::string>());
                    ecu.src_pkg.pkg_file.setByteSize(spf.at("byteSize").get<int64_t>());
                }
                download_policy->addDownloadEcuItem(ecu);
            }
            response.setDownloadPolicy(download_policy);

            // ── Install Policy ────────────────────────────────────────
            auto install_policy = std::make_shared<InstallPolicy>();
            const auto& ip = data.at("installPolicy");
            install_policy->setInstallRetryCount(ip.at("installRetryCount").get<int>());
            install_policy->setRollbackRetryCount(ip.at("rollbackRetryCount").get<int>());
            install_policy->setTotalEstimatedSeconds(ip.at("totalEstimatedSeconds").get<int>());
            if (!ip.at("autoInstallStartTime").is_null())
                install_policy->setAutoInstallStartTime(ip.at("autoInstallStartTime").get<int64_t>());
            if (!ip.at("autoInstallEndTime").is_null())
                install_policy->setAutoInstallEndTime(ip.at("autoInstallEndTime").get<int64_t>());
            if (!ip.at("recommendInstallTime").is_null())
                install_policy->setRecommendInstallTime(ip.at("recommendInstallTime").get<int64_t>());
            if (ip.contains("installPreconditions") && ip.at("installPreconditions").is_array()) {
                for (const auto& cg_json : ip.at("installPreconditions")) {
                    InstallConditionGroup cg;
                    cg.mode = cg_json.at("mode").get<int>();
                    for (const auto& rule_json : cg_json.at("rules")) {
                        ConditionRule cr;
                        cr.source_code   = rule_json.at("sourceCode").get<std::string>();
                        cr.signal_id     = rule_json.at("signalId").get<std::string>();
                        cr.signal_name   = rule_json.at("signalName").get<std::string>();
                        cr.relation_type = rule_json.at("relationType").get<int>();
                        for (const auto& expr_json : rule_json.at("expressions")) {
                            Expression expr;
                            expr.operator_type = expr_json.at("operatorType").get<int>();
                            expr.data_type     = expr_json.at("dataType").get<int>();
                            expr.data_length   = expr_json.at("dataLength").get<int>();
                            expr.value         = expr_json.at("value").get<std::string>();
                            expr.relation_type = expr_json.at("relationType").get<int>();
                            cr.expressions.push_back(expr);
                        }
                        cg.rules.push_back(cr);
                    }
                    install_policy->addInstallPrecondition(cg);
                }
            }
            if (ip.contains("dependenceEcuList") && ip.at("dependenceEcuList").is_array()) {
                for (const auto& dep_json : ip.at("dependenceEcuList")) {
                    DependenceEcuItem dep;
                    dep.type             = dep_json.at("type").get<int>();
                    dep.ecu_request_id   = dep_json.at("ecuRequestId").get<std::string>();
                    dep.ecu_sw_module_id = dep_json.at("ecuSwModuleId").get<std::string>();
                    for (const auto& res_json : dep_json.at("resources")) {
                        Resource res;
                        res.key   = res_json.at("key").get<std::string>();
                        res.value = res_json.at("value").get<std::string>();
                        dep.resources.push_back(res);
                    }
                    install_policy->addDependenceEcuItem(dep);
                }
            }
            for (const auto& rule_json : ip.at("ecuGroupRules")) {
                EcuGroupRule rule;
                rule.group_id                   = rule_json.at("groupId").get<int>();
                rule.on_failure_action          = rule_json.at("onFailureAction").get<int>();
                rule.group_rollback_retry_count = rule_json.at("groupRollbackRetryCount").get<int>();
                for (const auto& m_json : rule_json.at("groupEcus")) {
                    EcuGroupMember m;
                    m.ecu_request_id            = m_json.at("ecuRequestId").get<std::string>();
                    m.ecu_sw_module_id          = m_json.at("ecuSwModuleId").get<std::string>();
                    m.upgrade_priority          = m_json.at("upgradePriority").get<std::string>();
                    m.active_priority           = m_json.at("activePriority").get<int>();
                    m.is_pre_install_required   = m_json.at("isPreInstallRequired").get<int>();
                    m.upgrade_estimated_seconds = m_json.at("upgradeEstimatedSeconds").get<int>();
                    m.upgrade_timeout_seconds   = m_json.at("upgradeTimeoutSeconds").get<int>();
                    rule.group_ecus.push_back(m);
                }
                install_policy->addEcuGroupRule(rule);
            }
            response.setInstallPolicy(install_policy);

            // ── Display Policy ────────────────────────────────────────
            auto display_policy = std::make_shared<DisplayPolicy>();
            const auto& disp = data.at("displayPolicy");
            const auto& df = disp.at("displayFile");
            FileObject display_file;
            display_file.setName(df.at("name").get<std::string>());
            display_file.setDownloadUrl(df.at("downloadUrl").get<std::string>());
            display_file.setHashValue(df.at("hashValue").get<std::string>());
            display_file.setByteSize(df.at("byteSize").get<int64_t>());
            display_file.setAssemblyMode(df.at("assemblyMode").get<int>());
            if (df.contains("integrityPolicy") && df.at("integrityPolicy").is_object()) {
                const auto& dip_json = df.at("integrityPolicy");
                IntegrityPolicy dip_obj;
                dip_obj.encryptedFlag = dip_json.at("encryptedFlag").get<int>();
                if (!dip_json.at("sourceDigest").is_null())
                    dip_obj.sourceDigest = dip_json.at("sourceDigest").get<std::string>();
                if (!dip_json.at("sourceSize").is_null())
                    dip_obj.sourceSize = dip_json.at("sourceSize").get<int64_t>();
                if (!dip_json.at("decryptionKey").is_null())
                    dip_obj.decryptionKey = dip_json.at("decryptionKey").get<std::string>();
                if (!dip_json.at("chunkDecryptLen").is_null())
                    dip_obj.chunkDecryptLen = dip_json.at("chunkDecryptLen").get<int64_t>();
                for (const auto& seg_json : dip_json.at("segments")) {
                    FileSegment seg;
                    seg.segmentSize = seg_json.at("segmentSize").get<int64_t>();
                    seg.segmentType = seg_json.at("segmentType").get<int>();
                    seg.checksumInfo.digestAlg = seg_json.at("checksumInfo").at("digestAlg").get<int>();
                    seg.checksumInfo.digestHex = seg_json.at("checksumInfo").at("digestHex").get<std::string>();
                    if (seg_json.contains("segmentName") && !seg_json.at("segmentName").is_null())
                        seg.segmentName = seg_json.at("segmentName").get<std::string>();
                    dip_obj.segments.push_back(seg);
                }
                display_file.setIntegrityPolicy(dip_obj);
            }
            display_policy->setDisplayFile(display_file);
            DisplayInfo display_info;
            const auto& di = disp.at("displayInfo");
            display_info.vehicle_build_info.vehicle_display_version =
                di.at("vehicleBuildInfo").at("vehicleDisplayVersion").get<std::string>();
            display_info.vehicle_build_info.total_size =
                di.at("vehicleBuildInfo").at("totalSize").get<int64_t>();
            for (const auto& ed_json : di.at("ecuList")) {
                EcuDisplayInfo ed;
                ed.ecu_request_id   = ed_json.at("ecuRequestId").get<std::string>();
                ed.ecu_sw_module_id = ed_json.at("ecuSwModuleId").get<std::string>();
                ed.target_version   = ed_json.at("targetVersion").get<std::string>();
                ed.target_size      = ed_json.at("targetSize").get<int64_t>();
                display_info.ecu_list.push_back(ed);
            }
            display_policy->setDisplayInfo(display_info);
            response.setDisplayPolicy(display_policy);

        } catch (const json::exception& e) {
            std::cout << "[PROTOCOL] ERROR: upgrade/check JSON parse failed: " << e.what() << std::endl;
            return false;
        }

        std::cout << "[PROTOCOL] upgrade/check parsed into DTO successfully" << std::endl;
    }

    return true;
}

bool ProtocolManager::verifyTask(long long task_id) {
    std::cout << "[PROTOCOL] Calling task/verify for task " << task_id << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"taskId\":" << task_id << ","
        << "\"timestamp\":1705824000"
        << "}";

    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post(
        std::string("/vehicle-api/v2/") + device_id_ + "/task/verify",
        request_json,
        http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    if (http_resp.code != 20000) {
        std::cout << "[PROTOCOL] ERROR: task/verify failed with code " << http_resp.code << std::endl;
        return false;
    }

    return true;
}

bool ProtocolManager::report(
    const std::string& report_type,
    const std::string& report_data) {
    
    std::cout << "[PROTOCOL] Calling common/report, type: " << report_type << std::endl;

    // Build request JSON
    std::stringstream request_ss;
    request_ss << "{"
        << "\"sessionId\":\"" << session_id_ << "\","
        << "\"taskId\":" << task_id_ << ","
        << "\"strategyId\":" << strategy_id_ << ","
        << "\"timestamp\":1705824100,"
        << "\"reportType\":\"" << report_type << "\","
        << "\"reportData\":" << report_data
        << "}";

    std::string request_json = request_ss.str();

    // Send HTTP POST request
    HttpResponse http_resp;
    if (!http_client_->post(
        std::string("/vehicle-api/v2/") + device_id_ + "/common/report",
        request_json,
        http_resp)) {
        std::cout << "[PROTOCOL] ERROR: HTTP POST failed" << std::endl;
        return false;
    }

    if (http_resp.code != 20000) {
        std::cout << "[PROTOCOL] ERROR: common/report failed with code " << http_resp.code << std::endl;
        return false;
    }

    return true;
}

}  // namespace ota
