#pragma once

#include "include/services/interfaces/icloud_gateway.h"

namespace ota {

// Mock 云网关实现（返回硬编码的升级信息）
class MockCloudGateway : public ICloudGateway {
public:
    MockCloudGateway() = default;
    ~MockCloudGateway() override = default;

    std::shared_ptr<CheckUpgradeResponse> checkUpgrade(const CheckUpgradeRequest& request) override;
    std::shared_ptr<InfoSyncResponse> syncInfo(const InfoSyncRequest& request) override;
    std::shared_ptr<ReportResponse> report(const ReportRequest& request) override;

private:
    // 创建硬编码的升级响应
    std::shared_ptr<CheckUpgradeResponse> createMockUpgradeResponse();
};

} // namespace ota
