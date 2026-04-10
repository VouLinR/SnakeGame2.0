#ifndef TIMESYSTEM_H
#define TIMESYSTEM_H

#include <chrono>

class TimeSystem {
public:
    TimeSystem(int initialSpeed = 2);  // speed: 1=慢(200ms), 2=中(100ms), 3=快(50ms)
    
    // 检查是否应该进行游戏逻辑更新
    bool ShouldUpdate();
    
    // 记录本次更新的时间
    void RecordTime();
    
    // 设置游戏速度 (1-3)
    void SetGameSpeed(int speed);
    
    // 获取当前游戏速度
    int GetGameSpeed() const;
    
    // 获取帧率（用于显示）
    int GetFPS() const;

private:
    std::chrono::steady_clock::time_point lastUpdateTime;
    int gameSpeed;           // 1=慢, 2=中, 3=快
    long long updateIntervalMs;  // 毫秒间隔
    
    // 根据速度计算更新间隔
    void UpdateInterval();
};

#endif
