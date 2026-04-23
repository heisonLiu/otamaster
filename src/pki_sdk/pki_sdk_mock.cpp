#include "include/pki_sdk/pki_sdk.h"
#include <cstring>
#include <cstdlib>
#include <ctime>

namespace {
    // Mock state tracking
    struct MockAppHandle {
        char appFilePath[256];
        char baseUrl[256];
        char clientId[256];
        int initialized;
    };

    struct MockHashObj {
        unsigned int algoType;
        unsigned char buffer[1024];
        unsigned int bufferLen;
    };

    struct MockSymmKeyObj {
        unsigned char key[256];
        unsigned int keyLen;
        unsigned char iv[32];
        unsigned int ivLen;
        int encOrDec;
        unsigned int algoType;
    };
}

/* ========== Device Management ========== */

int IW_GetVersion(char *pcVersion) {
    if (!pcVersion) {
        return IW_R_MEMORY_ERR;
    }
    strcpy(pcVersion, "PKI_SDK_v2.1_MOCK");
    return IW_R_SUCCESS;
}

int IW_InitService(
    void **phAppHandle,
    const char *pcAppFilePath,
    const char *pcBaseUrl,
    const char *pcClientId,
    long long llCertChainFlag) {
    
    if (!phAppHandle || !pcAppFilePath || !pcBaseUrl) {
        return IW_R_INDATA_ERR;
    }

    MockAppHandle *handle = (MockAppHandle *)malloc(sizeof(MockAppHandle));
    if (!handle) {
        return IW_R_MEMORY_ERR;
    }

    strncpy(handle->appFilePath, pcAppFilePath, sizeof(handle->appFilePath) - 1);
    strncpy(handle->baseUrl, pcBaseUrl, sizeof(handle->baseUrl) - 1);
    if (pcClientId) {
        strncpy(handle->clientId, pcClientId, sizeof(handle->clientId) - 1);
    }
    handle->initialized = 1;

    *phAppHandle = (void *)handle;
    return IW_R_SUCCESS;
}

int IW_Finalize(void *hAppHandle) {
    if (!hAppHandle) {
        return IW_R_INDATA_ERR;
    }
    free(hAppHandle);
    return IW_R_SUCCESS;
}

int IW_NetConfig(
    const char *pcDnsServerAddress,
    const char *pcInterfaceName,
    unsigned short usLocalPort) {
    
    // Mock implementation - just validate inputs
    if (!pcDnsServerAddress || !pcInterfaceName) {
        return IW_R_INDATA_ERR;
    }
    return IW_R_SUCCESS;
}

/* ========== Certificate Management ========== */

int IW_GenerateCertificateSigningRequest(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    SGD_NAME_INFO *pstNameInfo,
    unsigned char *pucCertificateRequest,
    unsigned int *puiCertificateRequestLen) {
    
    if (!hAppHandle || !pucContainerName || !pstNameInfo || !pucCertificateRequest || !puiCertificateRequestLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock CSR data (minimal DER structure)
    const unsigned char mockCSR[] = {
        0x30, 0x82, 0x01, 0x00,  // SEQUENCE (256 bytes)
        0x30, 0x81, 0xc0,        // SEQUENCE (192 bytes)
        0x06, 0x09,              // OBJECT IDENTIFIER
        0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x09, 0x01  // pkcs-9
    };

    unsigned int mockLen = sizeof(mockCSR);
    if (*puiCertificateRequestLen < mockLen) {
        *puiCertificateRequestLen = mockLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucCertificateRequest, mockCSR, mockLen);
    *puiCertificateRequestLen = mockLen;
    return IW_R_SUCCESS;
}

int IW_GetUserCertificateFromServerByCsr(
    void *hAppHandle,
    char *pcBaseUrl,
    unsigned char *pucCertificateRequest,
    unsigned int uiCertificateRequestLen,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned char *pucCertificate,
    unsigned int *puiCertificateLen) {
    
    if (!hAppHandle || !pcBaseUrl || !pucCertificate || !puiCertificateLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock certificate data (minimal X.509)
    const unsigned char mockCert[] = {
        0x30, 0x82, 0x02, 0x00,  // SEQUENCE (512 bytes)
        0x30, 0x81, 0xc0,        // TBSCertificate
        0xa0, 0x03, 0x02, 0x01, 0x02  // version 3
    };

    unsigned int mockLen = sizeof(mockCert);
    if (*puiCertificateLen < mockLen) {
        *puiCertificateLen = mockLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucCertificate, mockCert, mockLen);
    *puiCertificateLen = mockLen;
    return IW_R_SUCCESS;
}

int IW_GetUserCertificateFromServerByAlias(
    void *hAppHandle,
    const char *pcRequestUrl,
    const char *pcAlias,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucCertificate,
    unsigned int *uiCertificateLen) {
    
    if (!hAppHandle || !pcRequestUrl || !pucCertificate || !uiCertificateLen) {
        return IW_R_INDATA_ERR;
    }

    const unsigned char mockCert[] = {0x30, 0x82, 0x02, 0x00};
    unsigned int mockLen = sizeof(mockCert);
    
    if (*uiCertificateLen < mockLen) {
        *uiCertificateLen = mockLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucCertificate, mockCert, mockLen);
    *uiCertificateLen = mockLen;
    return IW_R_SUCCESS;
}

int IW_GetCertificateStatus(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen) {
    
    return IW_R_SUCCESS;
}

int IW_CheckCertificateKeyMatcher(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen) {
    
    return IW_R_SUCCESS;
}

int IW_CheckCertificateAvailable(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucCertificate,
    unsigned int *uiCertificateLen) {
    
    if (!hAppHandle || !pucCertificate || !uiCertificateLen) {
        return IW_R_INDATA_ERR;
    }

    const unsigned char mockCert[] = {0x30, 0x82, 0x01, 0x00};
    unsigned int mockLen = sizeof(mockCert);
    
    if (*uiCertificateLen < mockLen) {
        *uiCertificateLen = mockLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucCertificate, mockCert, mockLen);
    *uiCertificateLen = mockLen;
    return IW_R_SUCCESS;
}

int IW_ImportCertificate(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned int uiSignFlag,
    unsigned char *pucCertificate,
    unsigned int uiCertificateLen) {
    
    return IW_R_SUCCESS;
}

int IW_ExportCertificate(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned int iSignFlag,
    unsigned char *pucCertificate,
    unsigned int *puiCertificateLen) {
    
    if (!hAppHandle || !pucCertificate || !puiCertificateLen) {
        return IW_R_INDATA_ERR;
    }

    const unsigned char mockCert[] = {0x30, 0x82, 0x01, 0x00};
    unsigned int mockLen = sizeof(mockCert);
    
    if (*puiCertificateLen < mockLen) {
        *puiCertificateLen = mockLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucCertificate, mockCert, mockLen);
    *puiCertificateLen = mockLen;
    return IW_R_SUCCESS;
}

int IW_RemoveCertificate(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    int iSignFlag) {
    
    return IW_R_SUCCESS;
}

int IW_GetTrustCertificateChainFromServer(
    void *hAppHandle,
    const char *pcRequestUrl,
    uint32_t uiCertificateChainFlag,
    unsigned char *pucCertificates,
    unsigned int *uiCertificatesLen) {
    
    if (!hAppHandle || !pcRequestUrl || !pucCertificates || !uiCertificatesLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock PEM certificate chain
    const char mockChain[] = 
        "-----BEGIN CERTIFICATE-----\n"
        "MIICljCCAX4CCQDe8oH3Q3Z5KDANBgkqhkiG9w0BAQsFADANMQswCQYDVQQGEwJ\n"
        "-----END CERTIFICATE-----\n";

    unsigned int mockLen = strlen(mockChain);
    if (*uiCertificatesLen < mockLen) {
        *uiCertificatesLen = mockLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucCertificates, (unsigned char *)mockChain, mockLen);
    *uiCertificatesLen = mockLen;
    return IW_R_SUCCESS;
}

int IW_ImportTrustedCertificateChain(
    void *hAppHandle,
    unsigned char *pucCertificates,
    unsigned int uiCertificatesLen) {
    
    return IW_R_SUCCESS;
}

int IW_ExportTrustedCertificateChain(
    void *hAppHandle,
    unsigned char *pucCertificates,
    unsigned int *puiCertificatesLen) {
    
    if (!hAppHandle || !pucCertificates || !puiCertificatesLen) {
        return IW_R_INDATA_ERR;
    }

    const char mockChain[] = "-----BEGIN CERTIFICATE-----\nMIIC...\n-----END CERTIFICATE-----\n";
    unsigned int mockLen = strlen(mockChain);
    
    if (*puiCertificatesLen < mockLen) {
        *puiCertificatesLen = mockLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucCertificates, (unsigned char *)mockChain, mockLen);
    *puiCertificatesLen = mockLen;
    return IW_R_SUCCESS;
}

int IW_RemoveTrustedCertificateChain(void *hAppHandle) {
    return IW_R_SUCCESS;
}

/* ========== Base64 Encoding/Decoding ========== */

int IW_Base64_Encode(
    unsigned char *pucInData,
    unsigned int puiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    if (!pucInData || !pucOutData || !puiOutDataLen) {
        return IW_R_INDATA_ERR;
    }

    // Simple base64 mock: output = 4/3 * input + padding
    unsigned int outLen = ((puiInDataLen + 2) / 3) * 4;
    if (*puiOutDataLen < outLen) {
        *puiOutDataLen = outLen;
        return IW_R_INDATA_LEN_ERR;
    }

    // Mock base64 encoding (just copy with padding for demo)
    memcpy(pucOutData, pucInData, puiInDataLen);
    *puiOutDataLen = puiInDataLen;
    return IW_R_SUCCESS;
}

int IW_Base64_Decode(
    unsigned char *pucInData,
    unsigned int puiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    if (!pucInData || !pucOutData || !puiOutDataLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock base64 decoding (just copy for demo)
    if (*puiOutDataLen < puiInDataLen) {
        *puiOutDataLen = puiInDataLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucOutData, pucInData, puiInDataLen);
    *puiOutDataLen = puiInDataLen;
    return IW_R_SUCCESS;
}

/* ========== Random Number Generation ========== */

int IW_GenRandom(
    unsigned int uiRandLen,
    unsigned char *pucRand) {
    
    if (!pucRand || uiRandLen == 0) {
        return IW_R_INDATA_ERR;
    }

    // Mock random generation using simple pattern
    srand((unsigned int)time(NULL));
    for (unsigned int i = 0; i < uiRandLen; i++) {
        pucRand[i] = (unsigned char)(rand() % 256);
    }
    return IW_R_SUCCESS;
}

/* ========== Hash Operations ========== */

int IW_Hash(
    unsigned int uiHashAlgoType,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    if (!pucInData || !pucOutData || !puiOutDataLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock hash output sizes
    unsigned int hashLen = 32;  // SHA256
    if (uiHashAlgoType == SGD_SHA512) {
        hashLen = 64;
    } else if (uiHashAlgoType == SGD_SHA1) {
        hashLen = 20;
    }

    if (*puiOutDataLen < hashLen) {
        *puiOutDataLen = hashLen;
        return IW_R_INDATA_LEN_ERR;
    }

    // Mock hash: just fill with pattern
    for (unsigned int i = 0; i < hashLen; i++) {
        pucOutData[i] = (unsigned char)((i + uiInDataLen) % 256);
    }
    *puiOutDataLen = hashLen;
    return IW_R_SUCCESS;
}

int IW_CreateHashObj(
    void **phHashObj,
    unsigned int uiHashAlgoType) {
    
    if (!phHashObj) {
        return IW_R_INDATA_ERR;
    }

    MockHashObj *hashObj = (MockHashObj *)malloc(sizeof(MockHashObj));
    if (!hashObj) {
        return IW_R_MEMORY_ERR;
    }

    hashObj->algoType = uiHashAlgoType;
    hashObj->bufferLen = 0;
    *phHashObj = (void *)hashObj;
    return IW_R_SUCCESS;
}

int IW_DestroyHashObj(void *hHashObj) {
    if (!hHashObj) {
        return IW_R_INDATA_ERR;
    }
    free(hHashObj);
    return IW_R_SUCCESS;
}

int IW_HashUpdate(
    void *hHashObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen) {
    
    if (!hHashObj || !pucInData) {
        return IW_R_INDATA_ERR;
    }

    MockHashObj *hashObj = (MockHashObj *)hHashObj;
    if (hashObj->bufferLen + uiInDataLen > sizeof(hashObj->buffer)) {
        return IW_R_MEMORY_ERR;
    }

    memcpy(hashObj->buffer + hashObj->bufferLen, pucInData, uiInDataLen);
    hashObj->bufferLen += uiInDataLen;
    return IW_R_SUCCESS;
}

int IW_HashFinal(
    void *hHashObj,
    unsigned char *pucOutData,
    unsigned int *uiOutDataLen) {
    
    if (!hHashObj || !pucOutData || !uiOutDataLen) {
        return IW_R_INDATA_ERR;
    }

    MockHashObj *hashObj = (MockHashObj *)hHashObj;
    
    unsigned int hashLen = 32;  // SHA256
    if (hashObj->algoType == SGD_SHA512) {
        hashLen = 64;
    } else if (hashObj->algoType == SGD_SHA1) {
        hashLen = 20;
    }

    if (*uiOutDataLen < hashLen) {
        *uiOutDataLen = hashLen;
        return IW_R_INDATA_LEN_ERR;
    }

    // Mock hash: combine buffer data
    for (unsigned int i = 0; i < hashLen; i++) {
        pucOutData[i] = (unsigned char)((hashObj->buffer[i % hashObj->bufferLen] + i) % 256);
    }
    *uiOutDataLen = hashLen;
    return IW_R_SUCCESS;
}

/* ========== RSA Key Management ========== */

int IW_GenRsaKeyPair(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned int uiKeyBits,
    unsigned int uiKeyUsage,
    unsigned int uiExportFlag) {
    
    return IW_R_SUCCESS;
}

int IW_GetRsaPublicKey(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned int uiKeyUsage,
    unsigned char *pucPublicKey,
    unsigned int *puiPublicKeyLen) {
    
    if (!hAppHandle || !pucPublicKey || !puiPublicKeyLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock RSA public key (2048-bit DER structure start)
    const unsigned char mockKey[] = {
        0x30, 0x82, 0x01, 0x22,  // SEQUENCE
        0x30, 0x0d,              // SEQUENCE
        0x06, 0x09, 0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x01, 0x01  // RSA OID
    };

    unsigned int mockLen = sizeof(mockKey);
    if (*puiPublicKeyLen < mockLen) {
        *puiPublicKeyLen = mockLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucPublicKey, mockKey, mockLen);
    *puiPublicKeyLen = mockLen;
    return IW_R_SUCCESS;
}

/* ========== RSA Sign/Verify ========== */

int IW_RsaSign(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned int uiHashAlgoType,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucSignature,
    unsigned int *puiSignatureLen) {
    
    if (!hAppHandle || !pucInData || !pucSignature || !puiSignatureLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock RSA signature (2048-bit = 256 bytes)
    unsigned int sigLen = 256;
    if (*puiSignatureLen < sigLen) {
        *puiSignatureLen = sigLen;
        return IW_R_INDATA_LEN_ERR;
    }

    // Mock signature data
    for (unsigned int i = 0; i < sigLen; i++) {
        pucSignature[i] = (unsigned char)((i + uiInDataLen) % 256);
    }
    *puiSignatureLen = sigLen;
    return IW_R_SUCCESS;
}

int IW_RsaSignFile(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned int uiHashAlgoType,
    const char *pcFileName,
    unsigned char *pucSignature,
    unsigned int *puiSignatureLen) {
    
    if (!hAppHandle || !pcFileName || !pucSignature || !puiSignatureLen) {
        return IW_R_INDATA_ERR;
    }

    unsigned int sigLen = 256;
    if (*puiSignatureLen < sigLen) {
        *puiSignatureLen = sigLen;
        return IW_R_INDATA_LEN_ERR;
    }

    for (unsigned int i = 0; i < sigLen; i++) {
        pucSignature[i] = (unsigned char)(i % 256);
    }
    *puiSignatureLen = sigLen;
    return IW_R_SUCCESS;
}

int IW_RsaVerifySign(
    unsigned int uiHashAlgoType,
    unsigned char *pucPublicKey,
    unsigned int uiPublicKeyLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucSignData,
    unsigned int uiSignDataLen) {
    
    if (!pucPublicKey || !pucInData || !pucSignData) {
        return IW_R_INDATA_ERR;
    }

    // Mock: always verify successfully
    return IW_R_SUCCESS;
}

int IW_RsaVerifySignFile(
    unsigned int uiHashAlgoType,
    unsigned char *pucPublicKey,
    unsigned int uiPublicKeyLen,
    const char *pucFileName,
    unsigned char *pucSignData,
    unsigned int uiSignDataLen) {
    
    if (!pucPublicKey || !pucFileName || !pucSignData) {
        return IW_R_INDATA_ERR;
    }

    return IW_R_SUCCESS;
}

int IW_RsaVerifySignByCert(
    unsigned int uiHashAlgoType,
    unsigned char *pucCertificate,
    unsigned int uiCertificateLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucSignData,
    unsigned int uiSignDataLen) {
    
    if (!pucCertificate || !pucInData || !pucSignData) {
        return IW_R_INDATA_ERR;
    }

    return IW_R_SUCCESS;
}

/* ========== RSA Encryption/Decryption ========== */

int IW_RsaEncrypt(
    unsigned char *pucPublicKey,
    unsigned int uiPublicKeyLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucData,
    unsigned int *puiDataLen) {
    
    if (!pucPublicKey || !pucInData || !pucData || !puiDataLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock RSA encryption (output = 256 bytes for 2048-bit key)
    unsigned int outLen = 256;
    if (*puiDataLen < outLen) {
        *puiDataLen = outLen;
        return IW_R_INDATA_LEN_ERR;
    }

    for (unsigned int i = 0; i < outLen; i++) {
        pucData[i] = (unsigned char)((i + uiInDataLen) % 256);
    }
    *puiDataLen = outLen;
    return IW_R_SUCCESS;
}

int IW_RsaEncryptByCert(
    unsigned char *pucCertificate,
    unsigned int uiCertificateLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucData,
    unsigned int *uiDataLen) {
    
    if (!pucCertificate || !pucInData || !pucData || !uiDataLen) {
        return IW_R_INDATA_ERR;
    }

    unsigned int outLen = 256;
    if (*uiDataLen < outLen) {
        *uiDataLen = outLen;
        return IW_R_INDATA_LEN_ERR;
    }

    for (unsigned int i = 0; i < outLen; i++) {
        pucData[i] = (unsigned char)((i * 2) % 256);
    }
    *uiDataLen = outLen;
    return IW_R_SUCCESS;
}

int IW_RsaDecrypt(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucData,
    unsigned int *puiDataLen) {
    
    if (!hAppHandle || !pucInData || !pucData || !puiDataLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock decryption: output is typically smaller than input
    unsigned int outLen = uiInDataLen / 2;
    if (*puiDataLen < outLen) {
        *puiDataLen = outLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucData, pucInData, outLen);
    *puiDataLen = outLen;
    return IW_R_SUCCESS;
}

/* ========== ECC Key Management ========== */

int IW_GenEccKeyPair(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned int uiAlgorithmID,
    unsigned int uiKeyUsage,
    unsigned int uiExportFlag) {
    
    return IW_R_SUCCESS;
}

int IW_GetEccPublicKey(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned int uiKeyUsage,
    unsigned char *pucPublicKey,
    unsigned int *puiPublicKeyLen) {
    
    if (!hAppHandle || !pucPublicKey || !puiPublicKeyLen) {
        return IW_R_INDATA_ERR;
    }

    const unsigned char mockKey[] = {0x30, 0x59, 0x30, 0x13};
    unsigned int mockLen = sizeof(mockKey);
    
    if (*puiPublicKeyLen < mockLen) {
        *puiPublicKeyLen = mockLen;
        return IW_R_INDATA_LEN_ERR;
    }

    memcpy(pucPublicKey, mockKey, mockLen);
    *puiPublicKeyLen = mockLen;
    return IW_R_SUCCESS;
}

/* ========== HMAC & HKDF ========== */

int IW_Hmac(
    unsigned int uiHashAlgoType,
    unsigned char *pucKey,
    unsigned int uiKeyLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    if (!pucKey || !pucInData || !pucOutData || !puiOutDataLen) {
        return IW_R_INDATA_ERR;
    }

    unsigned int hmacLen = 32;  // HMAC-SHA256
    if (uiHashAlgoType == SGD_SHA512) {
        hmacLen = 64;
    }

    if (*puiOutDataLen < hmacLen) {
        *puiOutDataLen = hmacLen;
        return IW_R_INDATA_LEN_ERR;
    }

    // [REPLACE_WITH_REAL_SDK] Mock HMAC: combine key and data
    // TODO: Replace with OpenSSL HMAC-SHA256/SHA512 implementation
    // Real implementation should use HMAC_Init_ex, HMAC_Update, HMAC_Final
    for (unsigned int i = 0; i < hmacLen; i++) {
        pucOutData[i] = (unsigned char)((pucKey[i % uiKeyLen] ^ pucInData[i % uiInDataLen]) + i);
    }
    *puiOutDataLen = hmacLen;
    return IW_R_SUCCESS;
}

int IW_Hkdf(
    unsigned int uiHashAlgoType,
    unsigned char *pucIkm,
    unsigned int uiIkmLen,
    unsigned char *pucSaltData,
    unsigned int uiSaltDataLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int puiOutDataLen) {
    
    if (!pucIkm || !pucInData || !pucOutData) {
        return IW_R_INDATA_ERR;
    }

    // Mock HKDF: simple derivation
    for (unsigned int i = 0; i < puiOutDataLen && i < 256; i++) {
        pucOutData[i] = (unsigned char)((pucIkm[i % uiIkmLen] + i) % 256);
    }
    return IW_R_SUCCESS;
}

/* ========== Symmetric Encryption ========== */

int IW_CreateSymmKeyObj(
    void **phSymmKeyObj,
    unsigned char *pucKey,
    unsigned int uiKeyLen,
    unsigned char *pucIV,
    unsigned int uiIVLen,
    unsigned int uiEncOrDec,
    unsigned int uiCryptoAlgoType) {
    
    if (!phSymmKeyObj || !pucKey || !pucIV) {
        return IW_R_INDATA_ERR;
    }

    MockSymmKeyObj *symmObj = (MockSymmKeyObj *)malloc(sizeof(MockSymmKeyObj));
    if (!symmObj) {
        return IW_R_MEMORY_ERR;
    }

    memcpy(symmObj->key, pucKey, uiKeyLen < sizeof(symmObj->key) ? uiKeyLen : sizeof(symmObj->key));
    symmObj->keyLen = uiKeyLen;
    memcpy(symmObj->iv, pucIV, uiIVLen < sizeof(symmObj->iv) ? uiIVLen : sizeof(symmObj->iv));
    symmObj->ivLen = uiIVLen;
    symmObj->encOrDec = uiEncOrDec;
    symmObj->algoType = uiCryptoAlgoType;

    *phSymmKeyObj = (void *)symmObj;
    return IW_R_SUCCESS;
}

int IW_DestroySymmKeyObj(void *hSymmKeyObj) {
    if (!hSymmKeyObj) {
        return IW_R_INDATA_ERR;
    }
    free(hSymmKeyObj);
    return IW_R_SUCCESS;
}

int IW_SymmEncrypt(
    void *hSymmKeyObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    if (!hSymmKeyObj || !pucInData || !pucOutData || !puiOutDataLen) {
        return IW_R_INDATA_ERR;
    }

    MockSymmKeyObj *symmObj = (MockSymmKeyObj *)hSymmKeyObj;
    unsigned int outLen = uiInDataLen;
    
    if (*puiOutDataLen < outLen) {
        *puiOutDataLen = outLen;
        return IW_R_INDATA_LEN_ERR;
    }

    // Mock encryption: XOR with key
    for (unsigned int i = 0; i < uiInDataLen; i++) {
        pucOutData[i] = pucInData[i] ^ symmObj->key[i % symmObj->keyLen];
    }
    *puiOutDataLen = outLen;
    return IW_R_SUCCESS;
}

int IW_SymmEncryptUpdate(
    void *hSymmKeyObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    return IW_SymmEncrypt(hSymmKeyObj, pucInData, uiInDataLen, pucOutData, puiOutDataLen);
}

int IW_SymmEncryptFinal(
    void *hSymmKeyObj,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    if (puiOutDataLen) {
        *puiOutDataLen = 0;
    }
    return IW_R_SUCCESS;
}

int IW_SymmDecrypt(
    void *hSymmKeyObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    if (!hSymmKeyObj || !pucInData || !pucOutData || !puiOutDataLen) {
        return IW_R_INDATA_ERR;
    }

    // Mock decryption: same as encryption (XOR is symmetric)
    return IW_SymmEncrypt(hSymmKeyObj, pucInData, uiInDataLen, pucOutData, puiOutDataLen);
}

int IW_SymmDecryptUpdate(
    void *hSymmKeyObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    return IW_SymmDecrypt(hSymmKeyObj, pucInData, uiInDataLen, pucOutData, puiOutDataLen);
}

int IW_SymmDecryptFinal(
    void *hSymmKeyObj,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen) {
    
    if (puiOutDataLen) {
        *puiOutDataLen = 0;
    }
    return IW_R_SUCCESS;
}

/* ========== HTTPS/TLS Support ========== */

int IW_GetSSLContext(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    void **ctx) {
    
    if (!hAppHandle || !ctx) {
        return IW_R_INDATA_ERR;
    }

    // Mock: return a non-null pointer (not a real SSL_CTX)
    *ctx = (void *)0xDEADBEEF;
    return IW_R_SUCCESS;
}

int IW_CurlEasySetOptCertsAndPrivateKey(
    void *curl,
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen) {
    
    if (!curl || !hAppHandle) {
        return IW_R_INDATA_ERR;
    }

    return IW_R_SUCCESS;
}
