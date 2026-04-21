#pragma once

#include <string>
#include <memory>

namespace ota::utils {

// ==================== 日志系统（单例） ====================
class Logger {
public:
    enum Level { TRACE = 0, DEBUG = 1, INFO = 2, WARN = 3, ERROR = 4 };
    
    static Logger& getInstance();
    
    void setLevel(Level lv) { current_level = lv; }
    void trace(const std::string& msg);
    void debug(const std::string& msg);
    void info(const std::string& msg);
    void warn(const std::string& msg);
    void error(const std::string& msg);
    
private:
    Logger();
    ~Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    Level current_level;
    
    void log(Level lv, const std::string& msg);
};

// 便捷宏定义
#define LOG_TRACE(msg) ota::utils::Logger::getInstance().trace(msg)
#define LOG_DEBUG(msg) ota::utils::Logger::getInstance().debug(msg)
#define LOG_INFO(msg) ota::utils::Logger::getInstance().info(msg)
#define LOG_WARN(msg) ota::utils::Logger::getInstance().warn(msg)
#define LOG_ERROR(msg) ota::utils::Logger::getInstance().error(msg)

} // namespace ota::utils
