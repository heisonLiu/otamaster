#pragma once

#include <string>
#include <memory>

namespace ota {

// 前置声明
class CheckUpgradeResponse;
class UpgradeStrategy;
class DownloadPolicy;
class InstallPolicy;
class DisplayPolicy;

// Mapper 接口（抽象基类）
class IVersionMapper {
public:
    virtual ~IVersionMapper() = default;

    // 从 CheckUpgradeResponse DTO 解析出 UpgradeStrategy
    virtual std::shared_ptr<UpgradeStrategy> parseUpgradeStrategy(const CheckUpgradeResponse& response) = 0;

    // 从 CheckUpgradeResponse DTO 解析出 DownloadPolicy
    virtual std::shared_ptr<DownloadPolicy> parseDownloadPolicy(const CheckUpgradeResponse& response) = 0;

    // 从 CheckUpgradeResponse DTO 解析出 InstallPolicy
    virtual std::shared_ptr<InstallPolicy> parseInstallPolicy(const CheckUpgradeResponse& response) = 0;

    // 从 CheckUpgradeResponse DTO 解析出 DisplayPolicy
    virtual std::shared_ptr<DisplayPolicy> parseDisplayPolicy(const CheckUpgradeResponse& response) = 0;
};

// 版本化 Mapper 工厂
class VersionedMapper {
public:
    // 获取对应版本的 Mapper 单例
    static IVersionMapper* GetMapper(const std::string& version);

private:
    VersionedMapper() = default;
};

} // namespace ota
