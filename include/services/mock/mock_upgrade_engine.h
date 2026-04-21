#pragma once

#include "include/services/interfaces/iupgrade_engine.h"

namespace ota {

// Mock 升级引擎实现（直接调用 Mapper）
class MockUpgradeEngine : public IUpgradeEngine {
public:
    MockUpgradeEngine() = default;
    ~MockUpgradeEngine() override = default;

    std::shared_ptr<UpgradeStrategy> parseUpgradeStrategy(const CheckUpgradeResponse& response) override;
    std::shared_ptr<DownloadPolicy> parseDownloadPolicy(const CheckUpgradeResponse& response) override;
    std::shared_ptr<InstallPolicy> parseInstallPolicy(const CheckUpgradeResponse& response) override;
    std::shared_ptr<DisplayPolicy> parseDisplayPolicy(const CheckUpgradeResponse& response) override;
};

} // namespace ota
