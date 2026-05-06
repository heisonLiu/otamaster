#include "include/http/http_client.h"
#include <iostream>
#include <ctime>
#include <sstream>

namespace ota {

HttpClient::HttpClient() : initialized_(false) {}

HttpClient::~HttpClient() {
    close();
}

bool HttpClient::initialize(const std::string& base_url) {
    base_url_ = base_url;
    initialized_ = true;
    std::cout << "[HTTP] Initialized with URL: " << base_url << std::endl;
    return true;
}

bool HttpClient::post(
    const std::string& endpoint,
    const std::string& request_body,
    HttpResponse& response) {
    
    if (!initialized_) {
        std::cout << "[HTTP] ERROR: Not initialized" << std::endl;
        return false;
    }

    std::cout << "[HTTP] POST " << endpoint << std::endl;

    // Mock: Generate response based on endpoint
    response.code = 20000;  // Success code
    response.headers["X-Response-Signature"] = "mock_signature_" + std::to_string(time(NULL));

    // Build common prefix: code/msg/timestamp (per spec 2.2.1)
    const std::string ts = std::to_string(static_cast<long long>(time(NULL)));
    const std::string prefix = std::string("{\n  \"code\": 20000,\n  \"msg\": \"success\",\n  \"timestamp\": ") + ts;

    // Endpoint-specific mock responses
    if (endpoint.find("/auth/init") != std::string::npos) {
        response.body = prefix + R"(,
  "data": {
    "deviceId": "e0984588053b2873a1d19f3e2b8c7d9e",
    "signKey": "0d5fdcf89147040a5c8b3f2e9a1d4c6e7b8f3a2c5d9e1f4a7b8c9d0e1f2a3b",
    "modelCode": "T1X_2024",
    "icpInfo": []
  }
})";
    }
    else if (endpoint.find("/config/fetch") != std::string::npos) {
        response.body = prefix + R"(,
  "data": {
    "configVersion": "CONF_20251027",
    "configFile": {
      "fileHash": "abc123def456",
      "fileSize": 1024,
      "fileUrl": "https://example.com/config"
    }
  }
})";
    }
    else if (endpoint.find("/upgrade/check") != std::string::npos) {
        response.body = prefix + R"(,
  "data": {
    "sessionId": "1774509851253VMX0rAWS",
    "taskId": 2009109195678208000,
    "strategyId": 2037047882768961500,
    "baselineVersion": "46",
    "upgradeMode": 3,
    "upgradeStrategy": {
      "validateSourceVersion": 1,
      "autoDownload": 1,
      "controlHighVoltage": 1,
      "controlPowerOn": 1,
      "enterOtaMode": 1,
      "autoInstall": 1,
      "validateTargetVersion": 1,
      "apkSelfUpgrade": 0
    },
    "downloadPolicy": {
      "downloadNetworkType": 2,
      "downloadTimeoutSeconds": 3600,
      "preDownloadConditions": [],
      "wifiInfos": [],
      "downloadEcuList": [
        {
          "ecuRequestId": "0x74A",
          "ecuSwModuleId": "0xD003",
          "srcPkg": null,
          "dstPkg": {
            "pkgType": 1,
            "sourceVersion": null,
            "targetVersion": "v2.0.0",
            "pkgFile": {
              "name": "firmware_ecu1.bin",
              "downloadUrl": "https://ota-server/firmware/ecu1.bin",
              "hashValue": "abc123def456",
              "byteSize": 1048576,
              "assemblyMode": 0,
              "integrityPolicy": {
                "encryptedFlag": 0,
                "sourceDigest": "abc123def456",
                "sourceSize": 1048576,
                "decryptionKey": null,
                "chunkDecryptLen": null,
                "segments": [
                  {"segmentSize": 1048576, "segmentType": 1, "checksumInfo": {"digestAlg": 3, "digestHex": "abc123def456"}}
                ]
              }
            }
          }
        }
      ]
    },
    "installPolicy": {
      "autoInstallStartTime": null,
      "autoInstallEndTime": null,
      "recommendInstallTime": null,
      "installRetryCount": 3,
      "rollbackRetryCount": 1,
      "totalEstimatedSeconds": 600,
      "installPreconditions": [
        {
          "mode": 3,
          "rules": [
            {
              "sourceCode": "0x2002",
              "signalId": "0x302",
              "signalName": "车速",
              "expressions": [
                {"operatorType": 5, "dataType": 2, "dataLength": 4, "value": "2", "relationType": 1}
              ],
              "relationType": 1
            }
          ]
        }
      ],
      "dependenceEcuList": [
        {"type": 1, "ecuRequestId": "0x74A", "ecuSwModuleId": "0xD003", "resources": [{"key": "ecuSwVersion", "value": "v1.0.0"}]},
        {"type": 2, "ecuRequestId": "0x74A", "ecuSwModuleId": "0xD003", "resources": [{"key": "ecuSwVersion", "value": "v2.0.0"}]}
      ],
      "ecuGroupRules": [
        {
          "groupId": 1,
          "onFailureAction": 1,
          "groupRollbackRetryCount": 0,
          "groupEcus": [
            {
              "ecuRequestId": "0x74A",
              "ecuSwModuleId": "0xD003",
              "upgradePriority": "0x000005",
              "activePriority": 0,
              "isPreInstallRequired": 0,
              "upgradeEstimatedSeconds": 300,
              "upgradeTimeoutSeconds": 600
            }
          ]
        }
      ]
    },
    "displayPolicy": {
      "displayFile": {
        "name": "hmi_resource.zip",
        "downloadUrl": "https://ota-server/hmi/resource.zip",
        "hashValue": "xyz789abc123",
        "byteSize": 524288,
        "assemblyMode": 0,
        "integrityPolicy": {
          "encryptedFlag": 0,
          "sourceDigest": null,
          "sourceSize": null,
          "decryptionKey": null,
          "chunkDecryptLen": null,
          "segments": [
            {"segmentSize": 524288, "segmentType": 1, "checksumInfo": {"digestAlg": 3, "digestHex": "xyz789abc123"}}
          ]
        }
      },
      "displayInfo": {
        "vehicleBuildInfo": {
          "vehicleDisplayVersion": "46",
          "totalSize": 2097152
        },
        "ecuList": [
          {
            "ecuRequestId": "0x74A",
            "ecuSwModuleId": "0xD003",
            "targetVersion": "v2.0.0",
            "targetSize": 1048576
          }
        ]
      }
    }
  }
})";
    }
    else if (endpoint.find("/task/verify") != std::string::npos) {
        response.body = prefix + "\n}";
    }
    else if (endpoint.find("/common/report") != std::string::npos) {
        response.body = prefix + "\n}";
    }
    else {
        // Default mock response
        response.body = prefix + "\n}";
    }

    std::cout << "[HTTP] Response code: " << response.code << std::endl;
    return true;
}

void HttpClient::close() {
    if (initialized_) {
        std::cout << "[HTTP] Closed" << std::endl;
        initialized_ = false;
    }
}

}  // namespace ota
