#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace ota {

/**
 * @brief 校验信息结构
 * 用于保存文件段的摘要和验证算法信息
 */
struct ChecksumInfo {
    int digestAlg;              // 摘要算法：3=SHA256, 4=SHA512
    std::string digestHex;      // 摘要值（十六进制字符串）
};

/**
 * @brief 文件段结构
 * 一个文件可能被分成多个段，每段有不同的用途和校验方式
 */
struct FileSegment {
    int64_t segmentSize;        // 文件段大小（字节）
    ChecksumInfo checksumInfo;  // 校验信息
    int segmentType;            // 文件段类型：1=原文件, 2=签名, 3=合并, 4=加密包, 5=原包sha512, 6=流式压缩
    std::string segmentName;    // 文件段名称（可选）
    int concatIndex;            // 拼接顺序（可选）
};

/**
 * @brief 文件完整性与加密策略
 * 保存文件的加密信息和完整性校验规则
 */
struct IntegrityPolicy {
    int encryptedFlag;          // 是否加密：0=否, 1=是
    std::string sourceDigest;   // 原始文件摘要（加密时下发）
    int64_t sourceSize;         // 原始文件大小（加密时下发）
    std::string decryptionKey;  // 解密密钥（加密时下发）
    int64_t chunkDecryptLen;    // 分段解密长度
    std::vector<FileSegment> segments;  // 文件段列表
};

/**
 * @brief 文件对象（对应协议中的 FileObject）
 * 代表一个可下载的文件，包含元数据和完整性校验信息
 * 
 * 用途：
 * - 固件包文件（firmware.bin）
 * - HMI 界面资源文件（hmi_resource.zip）
 * - 配置文件等
 */
class FileObject {
public:
    FileObject() = default;
    ~FileObject() = default;

    // ========== Getter / Setter ==========

    /// 文件名称（如：firmware_v2.0.0.bin）
    std::string getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    /// 下载链接（HTTPS URL）
    std::string getDownloadUrl() const { return download_url_; }
    void setDownloadUrl(const std::string& url) { download_url_ = url; }

    /// 文件 SHA256 摘要值（用于完整性校验）
    std::string getHashValue() const { return hash_value_; }
    void setHashValue(const std::string& hash) { hash_value_ = hash; }

    /// 文件大小（字节）
    int64_t getByteSize() const { return byte_size_; }
    void setByteSize(int64_t size) { byte_size_ = size; }

    /// 打包方式：0=ZIP压缩, 1=无压缩, 2=流式拼接
    int getAssemblyMode() const { return assembly_mode_; }
    void setAssemblyMode(int mode) { assembly_mode_ = mode; }

    /// 获取完整性和加密策略
    IntegrityPolicy* getIntegrityPolicy() { return &integrity_policy_; }
    void setIntegrityPolicy(const IntegrityPolicy& policy) { integrity_policy_ = policy; }

private:
    std::string name_;
    std::string download_url_;
    std::string hash_value_;
    int64_t byte_size_ = 0;
    int assembly_mode_ = 0;  // 0=ZIP压缩, 1=无压缩, 2=流式拼接
    IntegrityPolicy integrity_policy_;
};

} // namespace ota
