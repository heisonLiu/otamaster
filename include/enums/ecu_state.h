#pragma once

namespace ota {

// ==================== ECU状态 ====================
enum class ECUState {
    // 下载阶段
    DOWNLOAD_TO_BE,          // 未下载
    DOWNLOAD_ING,            // 下载中
    DOWNLOAD_PAUSED,         // 暂停
    DOWNLOAD_FAILED,         // 下载失败
    DOWNLOAD_FINISHED,       // 下载完成
    
    // 解压阶段
    UNPACK_PREPARE,          // 解压准备
    UNPACK_ING,              // 解压中
    UNPACK_FAILED,           // 解压失败
    UNPACK_SUCCESSED,        // 解压成功
    
    // 传输阶段
    TRANSFER_ING,            // 传输中
    TRANSFER_PAUSED,         // 传输暂停
    TRANSFER_FAILED,         // 传输失败
    TRANSFER_SUCCESSED,      // 传输成功
    
    // 安装阶段
    INSTALL_TO_BE,           // 未安装
    INSTALL_ING,             // 安装中
    INSTALL_FAILED,          // 安装失败
    INSTALL_SUCCESSED,       // 安装成功
    INSTALL_FAILED_ROLLBACK_SUCCESSED,  // 回滚成功
    INSTALL_FAILED_ROLLBACK_FAILED,     // 回滚失败
};

inline const char* ecu_state_string(ECUState state) {
    switch(state) {
        case ECUState::DOWNLOAD_TO_BE: return "DOWNLOAD_TO_BE";
        case ECUState::DOWNLOAD_ING: return "DOWNLOAD_ING";
        case ECUState::DOWNLOAD_FINISHED: return "DOWNLOAD_FINISHED";
        case ECUState::INSTALL_ING: return "INSTALL_ING";
        case ECUState::INSTALL_SUCCESSED: return "INSTALL_SUCCESSED";
        case ECUState::INSTALL_FAILED: return "INSTALL_FAILED";
        default: return "UNKNOWN_STATE";
    }
}

} // namespace ota
