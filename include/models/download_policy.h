#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include "file_object.h"
#include "install_policy.h"   // For InstallConditionGroup (preDownloadConditions)

namespace ota {

// 包信息（整包或差分包描述，用于描述每个 ECU 下载包的版本和文件信息）
struct DownloadPackage {
    int pkg_type = 1;               // 1=整包, 2=差分包
    std::string source_version;     // 差分包的源版本（pkgType=2 时有效）
    std::string target_version;     // 目标版本
    FileObject pkg_file;            // 升级包文件
    FileObject full_pkg_file;       // 整包文件（pkgType=2 时可选备用）
};

// ECU下载项（完整版，含 dstPkg/srcPkg）
struct DownloadEcuItem {
    std::string ecu_request_id;     // ECU诊断请求ID
    std::string ecu_sw_module_id;   // ECU软件模块ID
    DownloadPackage dst_pkg;        // 目标包（必须）
    bool has_src_pkg = false;       // 是否含差分源包
    DownloadPackage src_pkg;        // 差分源包（可选，has_src_pkg=true 时有效）
};

// WiFi信息
struct WifiInfo {
    std::string ssid;
    std::string password;
};

// 下载策略
class DownloadPolicy {
public:
    DownloadPolicy() = default;
    ~DownloadPolicy() = default;

    // 下载网络类型：1=仅WiFi, 2=任意网络, 3=仅运营商
    int getDownloadNetworkType() const { return download_network_type_; }
    void setDownloadNetworkType(int type) { download_network_type_ = type; }

    // 最大下载超时时间（秒）
    int getDownloadTimeoutSeconds() const { return download_timeout_seconds_; }
    void setDownloadTimeoutSeconds(int seconds) { download_timeout_seconds_ = seconds; }

    // 下载ECU列表
    const std::vector<DownloadEcuItem>& getDownloadEcuList() const { return download_ecu_list_; }
    void addDownloadEcuItem(const DownloadEcuItem& item) { download_ecu_list_.push_back(item); }
    void setDownloadEcuList(const std::vector<DownloadEcuItem>& list) { download_ecu_list_ = list; }

    // WiFi列表
    const std::vector<WifiInfo>& getWifiInfos() const { return wifi_infos_; }
    void addWifiInfo(const WifiInfo& wifi) { wifi_infos_.push_back(wifi); }

    // 下载前置条件列表（云端下发，通过 ConditionEngine 评估）
    const std::vector<InstallConditionGroup>& getPreDownloadConditions() const { return pre_download_conditions_; }
    void addPreDownloadCondition(const InstallConditionGroup& cond) { pre_download_conditions_.push_back(cond); }
    void setPreDownloadConditions(const std::vector<InstallConditionGroup>& conds) { pre_download_conditions_ = conds; }

private:
    int download_network_type_ = 2;  // 默认任意网络
    int download_timeout_seconds_ = 3600;  // 默认1小时
    std::vector<DownloadEcuItem> download_ecu_list_;
    std::vector<WifiInfo> wifi_infos_;
    std::vector<InstallConditionGroup> pre_download_conditions_;
};

} // namespace ota
