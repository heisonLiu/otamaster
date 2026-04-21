#pragma once

#include "../interfaces/IFirmwareService.h"

namespace ota::services {

// ==================== 模拟固件服务 ====================
class MockFirmwareService : public IFirmwareService {
public:
    bool download(const PackageInfo& pkg, ProgressCallback callback) override;
    bool verify(const PackageInfo& pkg) override;
    bool decrypt(const PackageInfo& pkg) override;
    bool unpack(const PackageInfo& pkg) override;
};

} // namespace ota::services
