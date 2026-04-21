#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <memory>
#include "../enums/ecu_state.h"
#include "../common/types.h"

namespace ota {

// ==================== 升级任务 ====================
struct UpgradeTask {
    std::string task_id;                // 任务ID
    std::vector<ECUId> ecu_list;        // ECU列表
    
    UpgradeTask() = default;
};

// ==================== ECU信息 ====================
struct ECUInfo {
    std::string ecu_request_id;         // 诊断请求ID (如 "0x74A")
    std::string ecu_sw_module_id;       // 软件模块ID (如 "0XD003")
    std::string part_number;            // 零件号
    std::string supplier_code;          // 供应商编码
    std::string current_version;        // 当前版本
    std::string target_version;         // 目标版本
    uint64_t target_size;               // 目标包大小(字节)
    ECUState state;                     // 当前状态
    std::string error_desc;             // 错误描述
    
    ECUInfo() : target_size(0), state(ECUState::DOWNLOAD_TO_BE) {}
};

// ==================== 包信息 ====================
struct PackageInfo {
    std::string name;                   // 文件名
    std::string download_url;           // 下载链接
    std::string hash_value;             // SHA256哈希值
    uint64_t byte_size;                 // 文件大小(字节)
    int assembly_mode;                  // 打包方式: 0=ZIP, 1=无压缩, 2=流式拼接
    bool encrypted_flag;                // 是否加密
    std::string decryption_key;         // 解密密钥
    
    PackageInfo() : byte_size(0), assembly_mode(0), encrypted_flag(false) {}
};

} // namespace ota

