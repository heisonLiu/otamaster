#pragma once

namespace ota {

// 升级策略（来自协议的 UpgradeStrategy）
class UpgradeStrategy {
public:
    UpgradeStrategy() = default;
    ~UpgradeStrategy() = default;

    // 是否校验源版本
    int getValidateSourceVersion() const { return validate_source_version_; }
    void setValidateSourceVersion(int flag) { validate_source_version_ = flag; }

    // 是否自动下载
    int getAutoDownload() const { return auto_download_; }
    void setAutoDownload(int flag) { auto_download_ = flag; }

    // 是否上下高压
    int getControlHighVoltage() const { return control_high_voltage_; }
    void setControlHighVoltage(int flag) { control_high_voltage_ = flag; }

    // 是否远程上下电
    int getControlPowerOn() const { return control_power_on_; }
    void setControlPowerOn(int flag) { control_power_on_ = flag; }

    // 是否进入OTA模式
    int getEnterOtaMode() const { return enter_ota_mode_; }
    void setEnterOtaMode(int flag) { enter_ota_mode_ = flag; }

    // 是否自动安装
    int getAutoInstall() const { return auto_install_; }
    void setAutoInstall(int flag) { auto_install_ = flag; }

    // 是否校验目标版本
    int getValidateTargetVersion() const { return validate_target_version_; }
    void setValidateTargetVersion(int flag) { validate_target_version_ = flag; }

    // 是否APK自升级
    int getApkSelfUpgrade() const { return apk_self_upgrade_; }
    void setApkSelfUpgrade(int flag) { apk_self_upgrade_ = flag; }

private:
    int validate_source_version_ = 0;
    int auto_download_ = 0;
    int control_high_voltage_ = 0;
    int control_power_on_ = 0;
    int enter_ota_mode_ = 0;
    int auto_install_ = 0;
    int validate_target_version_ = 0;
    int apk_self_upgrade_ = 0;
};

} // namespace ota
