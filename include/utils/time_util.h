#pragma once

#include <string>
#include <ctime>

namespace ota::utils {

// ==================== 时间工具 ====================
class TimeUtil {
public:
    // 获取当前时间戳（秒）
    static long getCurrentTimestamp();
    
    // 获取当前时间戳（毫秒）
    static long getCurrentTimestampMs();
    
    // 计算时间差（毫秒）
    static long getElapsedTime(long start_time_ms);
    
    // 格式化时间戳为字符串
    static std::string formatTimestamp(long timestamp);
    
    // 睡眠（毫秒）
    static void sleep(int ms);
};

} // namespace ota::utils
