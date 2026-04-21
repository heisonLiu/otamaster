#pragma once

namespace ota {

// ==================== 网络类型 ====================
enum class NetworkType {
    NETWORK_2G = 0,
    NETWORK_3G = 1,
    NETWORK_4G = 2,
    NETWORK_5G = 3,
    NETWORK_WIFI = 4,
    NETWORK_OTHER = 5,
};

inline const char* network_type_string(NetworkType type) {
    switch(type) {
        case NetworkType::NETWORK_2G: return "2G";
        case NetworkType::NETWORK_3G: return "3G";
        case NetworkType::NETWORK_4G: return "4G";
        case NetworkType::NETWORK_5G: return "5G";
        case NetworkType::NETWORK_WIFI: return "WiFi";
        case NetworkType::NETWORK_OTHER: return "Other";
        default: return "Unknown";
    }
}

} // namespace ota
