#pragma once

#include <memory>
#include "../../dto/v1/request/check_upgrade_request.h"
#include "../../dto/v1/response/check_upgrade_response.h"
#include "../../dto/v1/request/report_request.h"
#include "../../dto/v1/response/report_response.h"
#include "../../dto/v1/request/info_sync_request.h"
#include "../../dto/v1/response/info_sync_response.h"

namespace ota {

// 云网关接口（所有网络通信的抽象）
class ICloudGateway {
public:
    virtual ~ICloudGateway() = default;

    // 检测升级
    virtual std::shared_ptr<CheckUpgradeResponse> checkUpgrade(const CheckUpgradeRequest& request) = 0;

    // 同步车辆信息
    virtual std::shared_ptr<InfoSyncResponse> syncInfo(const InfoSyncRequest& request) = 0;

    // 上报进度/状态
    virtual std::shared_ptr<ReportResponse> report(const ReportRequest& request) = 0;
};

} // namespace ota
