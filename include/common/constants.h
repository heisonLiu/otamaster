#pragma once

namespace ota {

// ==================== 协议版本 ====================
constexpr const char* PROTOCOL_VERSION = "v1.0";
constexpr const char* SDK_VERSION = "v2.0.1";

// ==================== 超时配置 ====================
constexpr int CHECK_TIMEOUT_MS = 30000;       // 检测超时：30秒
constexpr int DOWNLOAD_TIMEOUT_MS = 3600000;  // 下载超时：1小时
constexpr int INSTALL_TIMEOUT_MS = 600000;    // 安装超时：10分钟
constexpr int PRECHECK_TIMEOUT_MS = 5000;     // 前置检查超时：5秒

// ==================== 重试配置 ====================
constexpr int MAX_RETRY_COUNT = 3;
constexpr int RETRY_INTERVAL_MS = 5000;

// ==================== 网络配置 ====================
constexpr int DOWNLOAD_CHUNK_SIZE = 1024 * 1024;     // 1MB
constexpr int MAX_CONCURRENT_DOWNLOADS = 1;
constexpr const char* DEFAULT_NETWORK_TYPE = "WiFi";

// ==================== 版本号格式 ====================
constexpr const char* VERSION_PATTERN = R"(\d+\.\d+\.\d+)";

// ==================== 错误码范围 ====================
constexpr int ERROR_CODE_MIN = 40000;
constexpr int ERROR_CODE_MAX = 60999;

} // namespace ota
