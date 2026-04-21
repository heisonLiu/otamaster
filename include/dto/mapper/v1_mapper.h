#pragma once

#include "versioned_mapper.h"

namespace ota {

// V1 版本 Mapper 实现
class V1Mapper : public IVersionMapper {
public:
    V1Mapper() = default;
    ~V1Mapper() override = default;

    std::shared_ptr<UpgradeStrategy> parseUpgradeStrategy(const CheckUpgradeResponse& response) override;
    std::shared_ptr<DownloadPolicy> parseDownloadPolicy(const CheckUpgradeResponse& response) override;
    std::shared_ptr<InstallPolicy> parseInstallPolicy(const CheckUpgradeResponse& response) override;
    std::shared_ptr<DisplayPolicy> parseDisplayPolicy(const CheckUpgradeResponse& response) override;
};

} // namespace ota
