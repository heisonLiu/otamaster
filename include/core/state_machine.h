#ifndef OTA_CORE_STATE_MACHINE_H
#define OTA_CORE_STATE_MACHINE_H

#include <memory>
#include <map>
#include <utility>
#include <iostream>
#include <string>
#include "../common/types.h"
#include "../common/events.h"
#include "../models/task.h"

namespace ota {

// ==================== 前置声明 ====================
class OtaContext;

// ==================== 状态接口 ====================
class IState {
public:
    virtual ~IState() = default;
    
    // 进入状态时执行的准备动作
    virtual void onEntry(OtaContext& ctx) = 0;
    
    // 状态中执行的实际动作（可能是异步的）
    virtual void do_action(OtaContext& ctx) = 0;
    
    // 状态处理事件
    virtual void handleEvent(OtaContext& ctx, Event event) = 0;
    
    // 退出状态时执行的清理动作
    virtual void onExit(OtaContext& ctx) = 0;
    
    // 获取当前状态类型
    virtual StateType type() const = 0;
    
    // 获取状态名称（用于日志）
    virtual std::string name() const = 0;
};

// ==================== 状态转移表 ====================
class StateMachine {
public:
    using Key = std::pair<StateType, Event>;
    using TransitionTable = std::map<Key, StateType>;
    
private:
    TransitionTable table;
    
public:
    // 添加状态转移规则
    void add(StateType from, Event e, StateType to) {
        table[{from, e}] = to;
    }
    
    // 查询下一状态
    StateType getNext(StateType from, Event e) const {
        auto it = table.find({from, e});
        return (it != table.end()) ? it->second : from;
    }
    
    // 判断转移是否存在
    bool hasTransition(StateType from, Event e) const {
        return table.find({from, e}) != table.end();
    }
    
    // 根据StateType创建State实例
    std::unique_ptr<IState> createState(StateType type) const;
};

} // namespace ota

#endif // OTA_CORE_STATE_MACHINE_H
