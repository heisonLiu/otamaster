#include "include/utils/logger.h"
#include <iostream>
#include <iomanip>
#include <ctime>

namespace ota::utils {

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() : current_level(INFO) {}

void Logger::trace(const std::string& msg) {
    if (current_level <= TRACE) log(TRACE, msg);
}

void Logger::debug(const std::string& msg) {
    if (current_level <= DEBUG) log(DEBUG, msg);
}

void Logger::info(const std::string& msg) {
    if (current_level <= INFO) log(INFO, msg);
}

void Logger::warn(const std::string& msg) {
    if (current_level <= WARN) log(WARN, msg);
}

void Logger::error(const std::string& msg) {
    if (current_level <= ERROR) log(ERROR, msg);
}

void Logger::log(Level lv, const std::string& msg) {
    const char* level_names[] = {"TRACE", "DEBUG", "INFO ", "WARN ", "ERROR"};
    
    // 获取当前时间
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    
    std::cout << "[" << std::put_time(&tm, "%H:%M:%S") << "] "
              << "[" << level_names[lv] << "] "
              << msg << std::endl;
}

} // namespace ota::utils
