#pragma once

#include <string>
#include <cstdint>

namespace ota {

// 信息同步响应 DTO
class InfoSyncResponse {
public:
    InfoSyncResponse() = default;
    ~InfoSyncResponse() = default;

    int getCode() const { return code_; }
    void setCode(int code) { code_ = code; }

    std::string getMsg() const { return msg_; }
    void setMsg(const std::string& msg) { msg_ = msg; }

    int64_t getTimestamp() const { return timestamp_; }
    void setTimestamp(int64_t ts) { timestamp_ = ts; }

    // code: 20000 = success, 20002 = config_update_required

private:
    int code_ = 0;
    std::string msg_;
    int64_t timestamp_ = 0;
};

} // namespace ota
