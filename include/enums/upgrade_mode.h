#pragma once

namespace ota {

// ==================== 升级模式 ====================
enum class UpgradeMode {
    NORMAL_DOWNLOAD_INSTALL = 1,      // 常规下载常规安装
    SILENT_DOWNLOAD_INSTALL = 2,      // 静默下载常规安装
    SILENT_DOWNLOAD_SILENT_INSTALL = 3, // 静默下载静默安装
    USB_UPGRADE = 11,                 // U盘升级
    RESCUE_UPGRADE = 12,              // 救援升级
    ASSEMBLY_LINE_UPGRADE = 13,       // 产线升级
    APK_SELF_UPGRADE = 14,            // APK自升级
    FORCED_UPGRADE = 15,              // 强制升级
    ONE_KEY_RESCUE = 16,              // 一键救援
    LOG_UPLOAD = 17,                  // 日志上报
};

inline const char* upgrade_mode_string(UpgradeMode mode) {
    switch(mode) {
        case UpgradeMode::NORMAL_DOWNLOAD_INSTALL: return "NORMAL_DOWNLOAD_INSTALL";
        case UpgradeMode::SILENT_DOWNLOAD_INSTALL: return "SILENT_DOWNLOAD_INSTALL";
        case UpgradeMode::SILENT_DOWNLOAD_SILENT_INSTALL: return "SILENT_DOWNLOAD_SILENT_INSTALL";
        case UpgradeMode::USB_UPGRADE: return "USB_UPGRADE";
        case UpgradeMode::FORCED_UPGRADE: return "FORCED_UPGRADE";
        default: return "UNKNOWN_MODE";
    }
}

} // namespace ota
