#include "../../include/utils/time_util.h"
#include <chrono>
#include <thread>
#include <ctime>
#include <sstream>
#include <iomanip>

namespace ota::utils {

long TimeUtil::getCurrentTimestamp() {
    return std::time(nullptr);
}

long TimeUtil::getCurrentTimestampMs() {
    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
}

long TimeUtil::getElapsedTime(long start_time_ms) {
    return getCurrentTimestampMs() - start_time_ms;
}

std::string TimeUtil::formatTimestamp(long timestamp) {
    time_t t = static_cast<time_t>(timestamp);
    auto tm = *std::localtime(&t);
    std::stringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

void TimeUtil::sleep(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

} // namespace ota::utils
