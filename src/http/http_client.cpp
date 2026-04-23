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
    response.headers["Content-Type"] = "application/json";
    response.headers["X-Response-Signature"] = "mock_signature_" + std::to_string(time(NULL));

    // Endpoint-specific mock responses
    if (endpoint.find("/auth/init") != std::string::npos) {
        response.body = R"({
  "code": 20000,
  "msg": "success",
  "data": {
    "deviceId": "e0984588053b2873a1d19f3e2b8c7d9e",
    "signKey": "0d5fdcf89147040a5c8b3f2e9a1d4c6e7b8f3a2c5d9e1f4a7b8c9d0e1f2a3b",
    "modelCode": "T1X_2024",
    "icpInfo": []
  }
})";
    }
    else if (endpoint.find("/config/fetch") != std::string::npos) {
        response.body = R"({
  "code": 20000,
  "msg": "success",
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
        response.body = R"({
  "code": 20000,
  "msg": "success",
  "data": {
    "sessionId": "1774509851253VMX0rAWS",
    "taskId": 2009109195678208000,
    "strategyId": 2037047882768961500,
    "baselineVersion": "v2.0.0",
    "upgradeMode": 3,
    "upgradeStrategy": {
      "strategyId": 2037047882768961500,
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
      "ecuList": [
        {
          "ecuRequestId": "0x74A",
          "ecuSwModuleId": "0xD003",
          "targetPackage": {
            "name": "firmware_ecu1.bin",
            "downloadUrl": "https://ota-server/firmware/ecu1.bin",
            "hashValue": "abc123def456",
            "byteSize": 1048576
          }
        }
      ]
    },
    "installPolicy": {
      "installRetryCount": 3,
      "rollbackRetryCount": 1,
      "totalEstimatedSeconds": 600,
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
              "activePriority": 1,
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
        "byteSize": 524288
      },
      "displayInfo": {
        "vehicleBuildInfo": {
          "vehicleDisplayVersion": "v2.0.0",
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
        response.body = R"({
  "code": 20000,
  "msg": "success"
})";
    }
    else if (endpoint.find("/common/report") != std::string::npos) {
        response.body = R"({
  "code": 20000,
  "msg": "success"
})";
    }
    else {
        // Default mock response
        response.body = R"({
  "code": 20000,
  "msg": "success"
})";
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
