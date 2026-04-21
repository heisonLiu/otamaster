#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include "file_object.h"

namespace ota {

// ECU下载项
struct DownloadEcuItem {
    std::string ecu_request_id;     // ECU诊断请求ID
    std::string ecu_sw_module_id;   // ECU软件模块ID
    // srcPkg 暂不支持（差分包）
    // dstPkg 中的 pkgFile 即为 FileObject
    FileObject target_package;      // 目标固件包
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

private:
    int download_network_type_ = 2;  // 默认任意网络
    int download_timeout_seconds_ = 3600;  // 默认1小时
    std::vector<DownloadEcuItem> download_ecu_list_;
    std::vector<WifiInfo> wifi_infos_;
};

} // namespace ota
