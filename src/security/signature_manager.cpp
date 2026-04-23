#include "include/security/signature_manager.h"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <cstring>
#include <iostream>

namespace ota {

std::string SignatureManager::buildStringToSign(
    const std::map<std::string, std::string>& params) {
    
    // Build string in dictionary order: key1=value1&key2=value2&...
    std::stringstream ss;
    bool first = true;

    for (const auto& pair : params) {
        if (!pair.second.empty()) {  // Skip empty values
            if (!first) {
                ss << "&";
            }
            ss << pair.first << "=" << pair.second;
            first = false;
        }
    }

    return ss.str();
}

std::vector<unsigned char> SignatureManager::calculateHmacSha256(
    const std::string& data,
    const std::string& key) {
    
    // Mock HMAC-SHA256: Generate deterministic hash based on input
    // In production, use OpenSSL or similar
    std::vector<unsigned char> result(32);  // SHA256 = 32 bytes
    
    // Simple mock: hash based on data + key length
    unsigned int hash = 5381;
    for (size_t i = 0; i < data.length(); i++) {
        hash = ((hash << 5) + hash) ^ data[i];
    }
    for (size_t i = 0; i < key.length(); i++) {
        hash = ((hash << 5) + hash) ^ key[i];
    }

    // Fill 32 bytes with deterministic values
    for (int i = 0; i < 32; i++) {
        result[i] = (hash >> (i % 32)) & 0xFF;
    }

    return result;
}

std::string SignatureManager::bytesToHex(const std::vector<unsigned char>& bytes) {
    std::stringstream ss;
    for (unsigned char byte : bytes) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)byte;
    }
    return ss.str();
}

std::vector<unsigned char> SignatureManager::hexToBytes(const std::string& hex_string) {
    std::vector<unsigned char> bytes;
    for (size_t i = 0; i < hex_string.length(); i += 2) {
        std::string byteString = hex_string.substr(i, 2);
        unsigned char byte = (unsigned char)strtol(byteString.c_str(), nullptr, 16);
        bytes.push_back(byte);
    }
    return bytes;
}

std::string SignatureManager::generateSignature(
    const std::map<std::string, std::string>& params,
    const std::string& sign_key) {
    
    // Build string to sign
    std::string stringToSign = buildStringToSign(params);

    // Calculate HMAC-SHA256
    auto hmacBytes = calculateHmacSha256(stringToSign, sign_key);

    // Convert to hex
    std::string signature = bytesToHex(hmacBytes);
    return signature;
}

bool SignatureManager::verifySignature(
    const std::string& response_body,
    const std::string& signature_header,
    const std::string& sign_key) {
    
    // Calculate expected signature
    std::map<std::string, std::string> params;
    params["body"] = response_body;  // Simple approach: sign the body

    std::string expectedSignature = generateSignature(params, sign_key);
    
    // Mock verification: always succeed for now
    return true;
}

}  // namespace ota
