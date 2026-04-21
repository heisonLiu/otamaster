#pragma once

#include <string>

namespace ota::adapters {

// ==================== HMI适配器接口 ====================
// 职责：与车机HMI通信（显示升级界面、获取用户交互）
class IHMIAdapter {
public:
    virtual ~IHMIAdapter() = default;
    
    // 显示升级界面
    virtual bool showUpgradeUI(const std::string& version, uint64_t pkg_size) = 0;
    
    // 显示升级进度
    virtual bool showProgress(int progress) = 0;
    
    // 显示升级成功
    virtual bool showSuccess(const std::string& version) = 0;
    
    // 显示升级失败
    virtual bool showError(const std::string& error_msg) = 0;
    
    // 等待用户确认
    virtual bool waitUserConfirm(int timeout_sec) = 0;
    
    // 获取用户输入
    virtual std::string getUserInput() = 0;
};

} // namespace ota::adapters
