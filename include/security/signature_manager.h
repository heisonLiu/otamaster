#ifndef SIGNATURE_MANAGER_H
#define SIGNATURE_MANAGER_H

#include <string>
#include <map>
#include <vector>

namespace ota {

class SignatureManager {
public:
    /**
     * Generate HMAC-SHA256 signature for request parameters
     * @param params: Request parameters as key-value map
     * @param sign_key: Signing key
     * @return Hex-encoded signature string
     */
    static std::string generateSignature(
        const std::map<std::string, std::string>& params,
        const std::string& sign_key
    );

    /**
     * Verify HMAC-SHA256 signature for response
     * @param response_body: Response body to verify
     * @param signature_header: Signature from response header
     * @param sign_key: Signing key
     * @return true if signature is valid
     */
    static bool verifySignature(
        const std::string& response_body,
        const std::string& signature_header,
        const std::string& sign_key
    );

private:
    /**
     * Build string to sign from parameters (dictionary order)
     * @param params: Request parameters
     * @return String to sign (key1=value1&key2=value2&...)
     */
    static std::string buildStringToSign(
        const std::map<std::string, std::string>& params
    );

    /**
     * Calculate HMAC-SHA256
     * @param data: Data to hash
     * @param key: Secret key
     * @return Raw HMAC-SHA256 bytes
     */
    static std::vector<unsigned char> calculateHmacSha256(
        const std::string& data,
        const std::string& key
    );

    /**
     * Convert bytes to hex string
     * @param bytes: Raw bytes
     * @return Hex string (lowercase)
     */
    static std::string bytesToHex(const std::vector<unsigned char>& bytes);

    /**
     * Convert hex string to bytes
     * @param hex_string: Hex string
     * @return Raw bytes
     */
    static std::vector<unsigned char> hexToBytes(const std::string& hex_string);
};

}  // namespace ota

#endif  // SIGNATURE_MANAGER_H
