#include "../include/data_structures/download_task.h"
#include <sstream>

namespace ota {

std::string DownloadTask::toString() const {
    std::stringstream ss;
    ss << "DownloadTask {\n"
       << "  task_id: " << task_id << "\n"
       << "  ecu_id: " << ecu_id << "\n"
       << "  file_size: " << file_size << " bytes\n"
       << "  url: " << url << "\n"
       << "  local_path: " << local_path << "\n"
       << "}";
    return ss.str();
}

bool DownloadTask::isValid() const {
    return !task_id.empty() && 
           !ecu_id.empty() && 
           !url.empty() && 
           file_size > 0;
}

} // namespace ota
