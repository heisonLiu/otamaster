#ifndef __PKI_SDK_H__
#define __PKI_SDK_H__

#include <stdint.h>
#include <stddef.h>

/**
 * ============================================================================
 * PKI Security SDK Header (Mock Version)
 * 
 * Based on Beijing Xin Changcheng PKI Security SDK v2.1
 * Interface Documentation: PKI安全SDK接口文档 v2.1
 * 
 * This is a mock header for development purposes.
 * When the actual SDK is available, replace this file with the official one.
 * All functions are assumed to return IW_R_SUCCESS for this mock implementation.
 * 
 * Responsibility: Provides cryptographic operations for OTA Master
 * - HMAC-SHA256 request signing
 * - RSA signature verification
 * - HTTPS/TLS support
 * - Symmetric encryption/decryption
 * - Certificate management
 * ============================================================================
 */

#ifdef __cplusplus
extern "C" {
#endif

/* ========== Return Codes ========== */
#define IW_R_SUCCESS                    0x00000000  // Operation successful
#define IW_R_UNKNOWN_ERR                0x02000001  // Unknown error
#define IW_R_NOT_SUPPORT_YET_ERR        0x02000002  // Feature not supported yet
#define IW_R_FILE_ERR                   0x02000003  // File operation error
#define IW_R_PROVIDER_TYPE_ERR          0x02000004  // Provider type error
#define IW_R_LOAD_PROVIDER_ERR          0x02000005  // Load provider failed
#define IW_R_ALGO_TYPE_ERR              0x02000007  // Algorithm type error
#define IW_R_NAME_LEN_ERR               0x02000008  // Name length error
#define IW_R_KEY_USAGE_ERR              0x02000009  // Key usage error
#define IW_R_NOT_INITIALIZE_ERR         0x02000011  // Module not initialized
#define IW_R_FILE_NOTFOUND_ERR          0x02000013  // File not found
#define IW_R_PIN_VERIFY_ERR             0x02000015  // PIN verification failed
#define IW_R_MEMORY_ERR                 0x02000016  // Memory allocation error
#define IW_R_TIMEOUT_ERR                0x02000101  // Network timeout
#define IW_R_CONNECT_ERR                0x02000102  // Network connection failed
#define IW_R_RESOLVE_HOST_ERR           0x02000103  // DNS resolution failed
#define IW_R_RESPONSE_ERR               0x02000104  // Response data error
#define IW_R_INDATA_LEN_ERR             0x02000200  // Input data length error
#define IW_R_INDATA_ERR                 0x02000201  // Input data error
#define IW_R_GEN_RAND_ERR               0x02000300  // Random generation failed
#define IW_R_HASH_ERR                   0x02000302  // Hash calculation failed
#define IW_R_GENKEY_ERR                 0x02000303  // Generate key pair failed
#define IW_R_ENC_ERR                    0x02000306  // Encryption failed
#define IW_R_DEC_ERR                    0x02000307  // Decryption failed
#define IW_R_KEY_NOTFOUND_ERR           0x02000309  // Key not found
#define IW_R_CERT_NOTFOUND_ERR          0x02000310  // Certificate not found
#define IW_R_CERT_REVOKED_ERR           0x02000316  // Certificate revoked
#define IW_R_CERT_NOT_YET_VALID_ERR     0x02000317  // Certificate not yet valid
#define IW_R_CERT_HAS_EXPIRED_ERR       0x02000318  // Certificate expired
#define IW_R_CERT_VERIFY_ERR            0x02000319  // Certificate verification failed
#define IW_R_SIGN_ERR                   0x02000406  // Signature failed
#define IW_R_VERIFY_ERR                 0x02000407  // Signature verification failed

/* ========== Hash Algorithm Identifiers ========== */
#define SGD_SHA1                        0x00000002  // SHA1
#define SGD_SHA256                      0x00000004  // SHA256
#define SGD_SHA512                      0x00000005  // SHA512
#define SGD_SM3                         0x00000001  // SM3 (Chinese standard)

/* ========== Crypto Algorithm Types ========== */
#define SGD_SM2                         0x00020100  // SM2
#define SGD_ECC                         0x00020000  // ECC
#define SGD_ED25519                     0x00020200  // ED25519
#define SGD_RSA                         0x00010000  // RSA
#define SGD_SM4                         0x00000100  // SM4
#define SGD_AES256                      0x00000101  // AES256

/* ========== Key Usage Types ========== */
#define SGD_KEYUSAGE_SIGN               1           // For signing
#define SGD_KEYUSAGE_ENC                0           // For encryption

/* ========== RSA Key Sizes ========== */
#define SGD_RSA_2048                    2048        // 2048-bit RSA
#define SGD_RSA_3072                    3072        // 3072-bit RSA
#define SGD_RSA_4096                    4096        // 4096-bit RSA

/* ========== Constants ========== */
#define SGD_MAX_COUNT                   256         // Maximum string length

/* ========== Type Definitions ========== */

typedef struct {
    char dn_c[SGD_MAX_COUNT];              /* Country */
    char dn_s[SGD_MAX_COUNT];              /* State */
    char dn_l[SGD_MAX_COUNT];              /* Locality */
    char dn_o[SGD_MAX_COUNT];              /* Organization */
    char dn_ou[SGD_MAX_COUNT];             /* Organizational Unit */
    char dn_sn[SGD_MAX_COUNT + 1];         /* Serial Number */
    char dn_cn[SGD_MAX_COUNT + 1];         /* Common Name */
    char dn_dc1[SGD_MAX_COUNT + 1];        /* Domain Component 1 */
    char dn_dc2[SGD_MAX_COUNT + 1];        /* Domain Component 2 */
    char dn_dc3[SGD_MAX_COUNT + 1];        /* Domain Component 3 */
    char dn_challengePassword[SGD_MAX_COUNT];  /* Challenge Password */
    char dn_subjectAltName[SGD_MAX_COUNT];     /* Subject Alt Name */
} SGD_NAME_INFO;

/* ========== Device Management Interfaces ========== */

int IW_GetVersion(char *pcVersion);

int IW_InitService(
    void **phAppHandle,
    const char *pcAppFilePath,
    const char *pcBaseUrl,
    const char *pcClientId,
    long long llCertChainFlag);

int IW_Finalize(void *hAppHandle);

int IW_NetConfig(
    const char *pcDnsServerAddress,
    const char *pcInterfaceName,
    unsigned short usLocalPort);

/* ========== Certificate Management Interfaces ========== */

int IW_GenerateCertificateSigningRequest(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    SGD_NAME_INFO *pstNameInfo,
    unsigned char *pucCertificateRequest,
    unsigned int *puiCertificateRequestLen);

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
    unsigned int *puiCertificateLen);

int IW_GetUserCertificateFromServerByAlias(
    void *hAppHandle,
    const char *pcRequestUrl,
    const char *pcAlias,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucCertificate,
    unsigned int *uiCertificateLen);

int IW_GetCertificateStatus(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen);

int IW_CheckCertificateKeyMatcher(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen);

int IW_CheckCertificateAvailable(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucCertificate,
    unsigned int *uiCertificateLen);

int IW_ImportCertificate(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned int uiSignFlag,
    unsigned char *pucCertificate,
    unsigned int uiCertificateLen);

int IW_ExportCertificate(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned int iSignFlag,
    unsigned char *pucCertificate,
    unsigned int *puiCertificateLen);

int IW_RemoveCertificate(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    int iSignFlag);

int IW_GetTrustCertificateChainFromServer(
    void *hAppHandle,
    const char *pcRequestUrl,
    uint32_t uiCertificateChainFlag,
    unsigned char *pucCertificates,
    unsigned int *uiCertificatesLen);

int IW_ImportTrustedCertificateChain(
    void *hAppHandle,
    unsigned char *pucCertificates,
    unsigned int uiCertificatesLen);

int IW_ExportTrustedCertificateChain(
    void *hAppHandle,
    unsigned char *pucCertificates,
    unsigned int *puiCertificatesLen);

int IW_RemoveTrustedCertificateChain(void *hAppHandle);

/* ========== Base64 Encoding/Decoding ========== */

int IW_Base64_Encode(
    unsigned char *pucInData,
    unsigned int puiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

int IW_Base64_Decode(
    unsigned char *pucInData,
    unsigned int puiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

/* ========== Random Number Generation ========== */

int IW_GenRandom(
    unsigned int uiRandLen,
    unsigned char *pucRand);

/* ========== Hash Operations ========== */

int IW_Hash(
    unsigned int uiHashAlgoType,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

int IW_CreateHashObj(
    void **phHashObj,
    unsigned int uiHashAlgoType);

int IW_DestroyHashObj(void *hHashObj);

int IW_HashUpdate(
    void *hHashObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen);

int IW_HashFinal(
    void *hHashObj,
    unsigned char *pucOutData,
    unsigned int *uiOutDataLen);

/* ========== RSA Key Management ========== */

int IW_GenRsaKeyPair(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned int uiKeyBits,
    unsigned int uiKeyUsage,
    unsigned int uiExportFlag);

int IW_GetRsaPublicKey(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned int uiKeyUsage,
    unsigned char *pucPublicKey,
    unsigned int *puiPublicKeyLen);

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
    unsigned int *puiSignatureLen);

int IW_RsaSignFile(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned int uiHashAlgoType,
    const char *pcFileName,
    unsigned char *pucSignature,
    unsigned int *puiSignatureLen);

int IW_RsaVerifySign(
    unsigned int uiHashAlgoType,
    unsigned char *pucPublicKey,
    unsigned int uiPublicKeyLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucSignData,
    unsigned int uiSignDataLen);

int IW_RsaVerifySignFile(
    unsigned int uiHashAlgoType,
    unsigned char *pucPublicKey,
    unsigned int uiPublicKeyLen,
    const char *pucFileName,
    unsigned char *pucSignData,
    unsigned int uiSignDataLen);

int IW_RsaVerifySignByCert(
    unsigned int uiHashAlgoType,
    unsigned char *pucCertificate,
    unsigned int uiCertificateLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucSignData,
    unsigned int uiSignDataLen);

/* ========== RSA Encryption/Decryption ========== */

int IW_RsaEncrypt(
    unsigned char *pucPublicKey,
    unsigned int uiPublicKeyLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucData,
    unsigned int *puiDataLen);

int IW_RsaEncryptByCert(
    unsigned char *pucCertificate,
    unsigned int uiCertificateLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucData,
    unsigned int *uiDataLen);

int IW_RsaDecrypt(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucData,
    unsigned int *puiDataLen);

/* ========== ECC Key Management ========== */

int IW_GenEccKeyPair(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    unsigned int uiAlgorithmID,
    unsigned int uiKeyUsage,
    unsigned int uiExportFlag);

int IW_GetEccPublicKey(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned int uiKeyUsage,
    unsigned char *pucPublicKey,
    unsigned int *puiPublicKeyLen);

/* ========== HMAC & HKDF ========== */

int IW_Hmac(
    unsigned int uiHashAlgoType,
    unsigned char *pucKey,
    unsigned int uiKeyLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

int IW_Hkdf(
    unsigned int uiHashAlgoType,
    unsigned char *pucIkm,
    unsigned int uiIkmLen,
    unsigned char *pucSaltData,
    unsigned int uiSaltDataLen,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int puiOutDataLen);

/* ========== Symmetric Encryption ========== */

int IW_CreateSymmKeyObj(
    void **phSymmKeyObj,
    unsigned char *pucKey,
    unsigned int uiKeyLen,
    unsigned char *pucIV,
    unsigned int uiIVLen,
    unsigned int uiEncOrDec,
    unsigned int uiCryptoAlgoType);

int IW_DestroySymmKeyObj(void *hSymmKeyObj);

int IW_SymmEncrypt(
    void *hSymmKeyObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

int IW_SymmEncryptUpdate(
    void *hSymmKeyObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

int IW_SymmEncryptFinal(
    void *hSymmKeyObj,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

int IW_SymmDecrypt(
    void *hSymmKeyObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

int IW_SymmDecryptUpdate(
    void *hSymmKeyObj,
    unsigned char *pucInData,
    unsigned int uiInDataLen,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

int IW_SymmDecryptFinal(
    void *hSymmKeyObj,
    unsigned char *pucOutData,
    unsigned int *puiOutDataLen);

/* ========== HTTPS/TLS Support ========== */

int IW_GetSSLContext(
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen,
    void **ctx);

int IW_CurlEasySetOptCertsAndPrivateKey(
    void *curl,
    void *hAppHandle,
    unsigned char *pucContainerName,
    unsigned int uiContainerNameLen,
    unsigned char *pucPin,
    unsigned int uiPinLen);

#ifdef __cplusplus
}
#endif

#endif  // __PKI_SDK_H__
