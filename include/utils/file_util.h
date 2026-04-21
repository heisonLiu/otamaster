#pragma once

#include <string>
#include <vector>

namespace ota::utils {

// ==================== 文件工具 ====================
class FileUtil {
public:
    // 检查文件是否存在
    static bool exists(const std::string& path);
    
    // 删除文件
    static bool remove(const std::string& path);
    
    // 获取文件大小（字节）
    static long getFileSize(const std::string& path);
    
    // 读取文件内容
    static std::string readFile(const std::string& path);
    
    // 写入文件
    static bool writeFile(const std::string& path, const std::string& content);
    
    // 追加文件
    static bool appendFile(const std::string& path, const std::string& content);
    
    // 创建目录
    static bool mkdir(const std::string& path);
    
    // 删除目录
    static bool rmdir(const std::string& path);
    
    // 列出目录中的文件
    static std::vector<std::string> listDir(const std::string& path);
};

} // namespace ota::utils
