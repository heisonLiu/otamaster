#ifndef OTA_DATA_STRUCTURES_DOWNLOAD_TASK_H
#define OTA_DATA_STRUCTURES_DOWNLOAD_TASK_H

#include <string>
#include <cstdint>

namespace ota {

// ==================== 下载任务定义 ====================

class DownloadTask {
public:
    std::string task_id;                // 下载任务ID
    std::string ecu_id;                 // 目标ECU ID
    std::string url;                    // 下载URL
    std::string local_path;             // 本地保存路径
    uint64_t file_size;                 // 文件大小
    std::string file_hash;              // SHA256哈希
    std::string encryption_algorithm;   // 加密算法（可选）
    std::string encryption_key;         // 加密密钥（可选）
    
    // 构造函数
    DownloadTask() : file_size(0) {}
    
    // 获取任务信息
    std::string toString() const;
    
    // 验证任务合法性
    bool isValid() const;
};

} // namespace ota

#endif // OTA_DATA_STRUCTURES_DOWNLOAD_TASK_H
