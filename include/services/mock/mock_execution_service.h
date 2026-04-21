#pragma once

#include "../interfaces/IExecutionService.h"

namespace ota::services {

// ==================== 模拟执行服务 ====================
class MockExecutionService : public IExecutionService {
public:
    bool enterOTAMode() override;
    bool exitOTAMode() override;
    bool flash(const ECUInfo& ecu, const PackageInfo& pkg, StatusCallback callback) override;
    FlashStatus getFlashStatus(const ECUInfo& ecu) override;
    bool rollback(const ECUInfo& ecu) override;
    bool activate(const ECUInfo& ecu) override;
    bool readECUInfo(ECUInfo& ecu) override;
};

} // namespace ota::services
