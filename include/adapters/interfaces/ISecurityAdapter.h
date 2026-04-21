#pragma once

#include <string>
#include <vector>

namespace ota::adapters {

// ==================== 安全适配器接口 ====================
// 职责：密钥管理、签名验证、加密解密
class ISecurityAdapter {
public:
    virtual ~ISecurityAdapter() = default;
    
    // 计算SHA256哈希
    virtual std::string calculateSHA256(const std::string& data) = 0;
    
    // 计算文件SHA256
    virtual std::string calculateFileSHA256(const std::string& file_path) = 0;
    
    // 验证RSA签名
    virtual bool verifyRSASignature(const std::string& data, 
                                     const std::string& signature,
                                     const std::string& public_key) = 0;
    
    // HMAC-SHA256签名
    virtual std::string hmacSHA256(const std::string& key, 
                                   const std::string& data) = 0;
    
    // AES解密（ECB模式）
    virtual bool decryptAES(const std::string& encrypted_data,
                            const std::string& key,
                            std::string& decrypted_data) = 0;
    
    // 获取签名密钥
    virtual std::string getSignKey() = 0;
    
    // 设置公钥
    virtual bool setPublicKey(const std::string& public_key) = 0;
};

} // namespace ota::adapters
