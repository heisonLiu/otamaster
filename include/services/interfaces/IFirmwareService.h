#pragma once

#include <string>
#include <functional>
#include "../../models/task.h"
#include "../../enums/error_code.h"

namespace ota::services {

// ==================== 固件服务接口 ====================
// 职责：下载、验证、存储固件包
class IFirmwareService {
public:
    virtual ~IFirmwareService() = default;
    
    // 进度回调（下载/传输进度）
    using ProgressCallback = std::function<void(int progress)>;
    
    // 从指定URL下载固件（支持断点续传）
    virtual bool download(const PackageInfo& pkg, ProgressCallback callback) = 0;
    
    // 验证固件完整性（SHA256/RSA签名）
    virtual bool verify(const PackageInfo& pkg) = 0;
    
    // 解密固件（如果加密）
    virtual bool decrypt(const PackageInfo& pkg) = 0;
    
    // 解压固件包
    virtual bool unpack(const PackageInfo& pkg) = 0;
    
    // 存储固件到本地（持久化）
    virtual bool store(const PackageInfo& pkg) = 0;
    
    // 检索已存储的固件
    virtual bool retrieve(const PackageInfo& pkg) = 0;
    
    // 清理临时文件
    virtual bool cleanup(const PackageInfo& pkg) = 0;
};

} // namespace ota::services
