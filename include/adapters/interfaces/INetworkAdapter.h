#pragma once

#include <string>

namespace ota::adapters {

// ==================== 网络适配器接口 ====================
// 职责：网络连接管理（WiFi/4G/5G检测、连接状态、质量评估）
class INetworkAdapter {
public:
    virtual ~INetworkAdapter() = default;
    
    // 网络类型
    enum class NetworkType {
        NONE, WIFI, CELLULAR_2G, CELLULAR_3G, CELLULAR_4G, CELLULAR_5G
    };
    
    // 获取当前网络类型
    virtual NetworkType getCurrentNetworkType() = 0;
    
    // 检查是否有网络连接
    virtual bool isConnected() = 0;
    
    // 获取信号强度（0-100%）
    virtual int getSignalStrength() = 0;
    
    // 获取带宽估计（Mbps）
    virtual float getBandwidth() = 0;
    
    // 检查是否满足下载条件
    virtual bool canDownload(NetworkType required_type) = 0;
    
    // 连接到WiFi
    virtual bool connectToWiFi(const std::string& ssid, const std::string& password) = 0;
    
    // 断开WiFi
    virtual bool disconnectWiFi() = 0;
};

} // namespace ota::adapters
