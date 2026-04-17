#include "../include/data_structures/install_policy.h"
#include <sstream>

namespace ota {

std::string InstallPolicy::toString() const {
    std::stringstream ss;
    ss << "InstallPolicy {\n"
       << "  strategy: " << static_cast<int>(upgrade_strategy) << "\n"
       << "  min_battery: " << static_cast<int>(min_battery_percent) << "%\n"
       << "  max_vehicle_speed: " << max_vehicle_speed << " km/h\n"
       << "  ecu_sequence: " << ecu_sequence.size() << " ECUs\n"
       << "  max_retry: " << max_retry_count << "\n"
       << "  support_rollback: " << (support_rollback ? "true" : "false") << "\n"
       << "}";
    return ss.str();
}

} // namespace ota
