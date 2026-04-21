#pragma once

#include <memory>
#include "../../dto/v1/response/check_upgrade_response.h"
#include "../../models/upgrade_strategy.h"
#include "../../models/download_policy.h"
#include "../../models/install_policy.h"
#include "../../models/display_policy.h"

namespace ota {

// 升级决策引擎接口（解析和决策）
class IUpgradeEngine {
public:
    virtual ~IUpgradeEngine() = default;

    // 解析升级策略
    virtual std::shared_ptr<UpgradeStrategy> parseUpgradeStrategy(const CheckUpgradeResponse& response) = 0;

    // 解析下载策略
    virtual std::shared_ptr<DownloadPolicy> parseDownloadPolicy(const CheckUpgradeResponse& response) = 0;

    // 解析安装策略
    virtual std::shared_ptr<InstallPolicy> parseInstallPolicy(const CheckUpgradeResponse& response) = 0;

    // 解析显示策略
    virtual std::shared_ptr<DisplayPolicy> parseDisplayPolicy(const CheckUpgradeResponse& response) = 0;
};

} // namespace ota
