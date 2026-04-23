#include "include/utils/storage_manager.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <ctime>

namespace ota::utils {

StorageManager::StorageManager() {
    std::cout << "[STORAGE] Initialized (state: " << state_file << ", errors: " << error_file << ")" << std::endl;
}

StorageManager::~StorageManager() {
}

bool StorageManager::saveState(const OtaStateSnapshot& snapshot) {
    std::ofstream file(state_file);
    if (!file.is_open()) {
        std::cerr << "[STORAGE] ERROR: Failed to open file: " << state_file << std::endl;
        return false;
    }
    
    // 简单的JSON格式（不用第三方库）
    file << "{\n";
    file << "  \"state\": " << static_cast<int>(snapshot.current_state) << ",\n";
    file << "  \"progress\": " << snapshot.progress << ",\n";
    file << "  \"task_id\": \"" << snapshot.task_id << "\",\n";
    file << "  \"session_id\": \"" << snapshot.session_id << "\",\n";
    file << "  \"device_id\": \"" << snapshot.device_id << "\",\n";
    file << "  \"timestamp\": " << snapshot.timestamp << "\n";
    file << "}\n";
    
    file.close();
    
    std::cout << "[STORAGE] State saved - state:" << static_cast<int>(snapshot.current_state)
              << " progress:" << snapshot.progress << "%" << std::endl;
    return true;
}

bool StorageManager::loadState(OtaStateSnapshot& snapshot) {
    std::ifstream file(state_file);
    if (!file.is_open()) {
        std::cout << "[STORAGE] No saved state found" << std::endl;
        return false;
    }
    
    std::string line;
    
    // 简单的行解析（实际项目用JSON库）
    while (std::getline(file, line)) {
        if (line.find("\"state\"") != std::string::npos) {
            size_t pos = line.find(':');
            int state_val = std::stoi(line.substr(pos + 1, line.find(',') - pos - 1));
            snapshot.current_state = static_cast<StateType>(state_val);
        }
        else if (line.find("\"progress\"") != std::string::npos) {
            size_t pos = line.find(':');
            snapshot.progress = std::stoi(line.substr(pos + 1, line.find(',') - pos - 1));
        }
        else if (line.find("\"task_id\"") != std::string::npos) {
            size_t start = line.find('"', line.find(':')) + 1;
            size_t end = line.find('"', start);
            snapshot.task_id = line.substr(start, end - start);
        }
        else if (line.find("\"session_id\"") != std::string::npos) {
            size_t start = line.find('"', line.find(':')) + 1;
            size_t end = line.find('"', start);
            snapshot.session_id = line.substr(start, end - start);
        }
        else if (line.find("\"device_id\"") != std::string::npos) {
            size_t start = line.find('"', line.find(':')) + 1;
            size_t end = line.find('"', start);
            snapshot.device_id = line.substr(start, end - start);
        }
        else if (line.find("\"timestamp\"") != std::string::npos) {
            size_t pos = line.find(':');
            snapshot.timestamp = std::stol(line.substr(pos + 1, line.find('}') - pos - 1));
        }
    }
    
    file.close();
    
    std::cout << "[STORAGE] State restored - state:" << static_cast<int>(snapshot.current_state)
              << " progress:" << snapshot.progress << "%" << std::endl;
    return true;
}

bool StorageManager::hasState() const {
    std::ifstream file(state_file);
    bool exists = file.good();
    if (exists) {
        std::cout << "[STORAGE] Found saved state" << std::endl;
    }
    return exists;
}

bool StorageManager::clearState() {
    bool result = std::remove(state_file.c_str()) == 0;
    if (result) {
        std::cout << "[STORAGE] State cleared" << std::endl;
    }
    return result;
}

bool StorageManager::saveError(const ErrorRecord& record) {
    std::ofstream file(error_file, std::ios::app);  // 追加模式
    if (!file.is_open()) {
        std::cerr << "[STORAGE] ERROR: Failed to open error file" << std::endl;
        return false;
    }
    
    file << "{\n";
    file << "  \"error_code\": " << record.error_code << ",\n";
    file << "  \"error_message\": \"" << record.error_message << "\",\n";
    file << "  \"source\": \"" << record.source << "\",\n";
    file << "  \"retry_count\": " << record.retry_count << ",\n";
    file << "  \"timestamp\": " << record.timestamp << "\n";
    file << "},\n";
    
    file.close();
    
    std::cout << "[STORAGE] Error saved - code:" << record.error_code
              << " source:" << record.source << std::endl;
    return true;
}

bool StorageManager::loadErrors(std::vector<ErrorRecord>& records) {
    std::ifstream file(error_file);
    if (!file.is_open()) {
        std::cout << "[STORAGE] No error history found" << std::endl;
        return false;
    }
    
    // 简单读取（实际项目用JSON库）
    ErrorRecord record;
    std::string line;
    
    while (std::getline(file, line)) {
        if (line.find("\"error_code\"") != std::string::npos) {
            size_t pos = line.find(':');
            record.error_code = std::stoi(line.substr(pos + 1));
        }
        else if (line.find("\"error_message\"") != std::string::npos) {
            size_t start = line.find('"', line.find(':')) + 1;
            size_t end = line.find('"', start);
            record.error_message = line.substr(start, end - start);
        }
        else if (line.find("\"source\"") != std::string::npos) {
            size_t start = line.find('"', line.find(':')) + 1;
            size_t end = line.find('"', start);
            record.source = line.substr(start, end - start);
        }
        else if (line.find("\"timestamp\"") != std::string::npos) {
            size_t pos = line.find(':');
            record.timestamp = std::stol(line.substr(pos + 1));
            records.push_back(record);
        }
    }
    
    file.close();
    
    std::cout << "[STORAGE] Loaded " << records.size() << " error records" << std::endl;
    return !records.empty();
}

bool StorageManager::clearErrors() {
    bool result = std::remove(error_file.c_str()) == 0;
    if (result) {
        std::cout << "[STORAGE] Error history cleared" << std::endl;
    }
    return result;
}

} // namespace ota::utils
