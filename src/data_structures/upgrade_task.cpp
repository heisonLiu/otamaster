#include "../include/data_structures/upgrade_task.h"
#include <sstream>

namespace ota {

std::string UpgradeTask::toString() const {
    std::stringstream ss;
    ss << "UpgradeTask {\n"
       << "  task_id: " << task_id << "\n"
       << "  target_version: " << target_version << "\n"
       << "  vin: " << vin << "\n"
       << "  strategy: " << static_cast<int>(strategy) << "\n"
       << "  package_size: " << package_size << " bytes\n"
       << "  ecu_count: " << ecu_list.size() << "\n"
       << "}";
    return ss.str();
}

bool UpgradeTask::isValid() const {
    return !task_id.empty() && 
           !target_version.empty() && 
           !vin.empty() && 
           !ecu_list.empty() &&
           package_size > 0;
}

} // namespace ota
