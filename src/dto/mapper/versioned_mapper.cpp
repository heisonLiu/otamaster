// ==================== 版本化Mapper工厂实现 ====================
// 职责：根据协议版本号返回对应的Mapper单例
// 目的：支持协议升级（v1、v2、v3等），不同版本有不同的转换逻辑
// 日志：记录Mapper选择和版本信息

#include "include/dto/mapper/versioned_mapper.h"
#include "include/dto/mapper/v1_mapper.h"
#include "include/utils/logger.h"

namespace ota {

static V1Mapper g_v1_mapper;  // 全局单例：v1协议映射器

// [VersionedMapper] 工厂方法 - 根据版本号获取Mapper
IVersionMapper* VersionedMapper::GetMapper(const std::string& version) {
    auto& logger = ota::utils::Logger::getInstance();
    
    if (version == "v1" || version.empty()) {
        logger.debug("[VersionedMapper::GetMapper] Returning V1 Mapper (version=" + version + ")");
        return &g_v1_mapper;
    }
    
    // TODO: Phase 2 support more versions (v2, v3, etc.)
    logger.warn("[VersionedMapper::GetMapper] Unknown version: " + version + ", using default V1 Mapper");
    return &g_v1_mapper;
}

} // namespace ota
