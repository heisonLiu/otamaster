#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include <string>
#include <vector>
#include <ctime>
#include "include/common/types.h"

namespace ota::utils {

// ==================== 数据结构 ====================

struct OtaStateSnapshot {
    StateType current_state;
    int progress;
    std::string task_id;
    std::string session_id;
    std::string device_id;
    long timestamp;
};

struct ErrorRecord {
    int error_code;
    std::string error_message;
    std::string source;
    int retry_count;
    long timestamp;
};

// ==================== 存储管理器 ====================

class StorageManager {
private:
    std::string state_file = "ota_state.json";
    std::string error_file = "ota_errors.json";
    std::vector<ErrorRecord> error_history;

public:
    StorageManager();
    ~StorageManager();
    
    // 状态管理
    bool saveState(const OtaStateSnapshot& snapshot);
    bool loadState(OtaStateSnapshot& snapshot);
    bool hasState() const;
    bool clearState();
    
    // 错误管理
    bool saveError(const ErrorRecord& record);
    bool loadErrors(std::vector<ErrorRecord>& records);
    bool clearErrors();
    
    // 工具方法
    std::string getStateFilePath() const { return state_file; }
    std::string getErrorFilePath() const { return error_file; }
};

} // namespace ota::utils

#endif // STORAGE_MANAGER_H
