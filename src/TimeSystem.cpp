#include "TimeSystem.h"

TimeSystem::TimeSystem(int initialSpeed)
    : gameSpeed(initialSpeed), updateIntervalMs(100) {
    lastUpdateTime = std::chrono::steady_clock::now();
    UpdateInterval();
}

bool TimeSystem::ShouldUpdate() {
    auto currentTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        currentTime - lastUpdateTime
    ).count();
    
    return elapsed >= updateIntervalMs;
}

void TimeSystem::RecordTime() {
    lastUpdateTime = std::chrono::steady_clock::now();
}

void TimeSystem::SetGameSpeed(int speed) {
    if (speed >= 1 && speed <= 3) {
        gameSpeed = speed;
        UpdateInterval();
    }
}

int TimeSystem::GetGameSpeed() const {
    return gameSpeed;
}

int TimeSystem::GetFPS() const {
    return 1000 / updateIntervalMs;
}

void TimeSystem::UpdateInterval() {
    // 速度映射：1=200ms, 2=100ms, 3=50ms
    switch (gameSpeed) {
        case 1:
            updateIntervalMs = 200;  // 5 FPS
            break;
        case 2:
            updateIntervalMs = 100;  // 10 FPS
            break;
        case 3:
            updateIntervalMs = 50;   // 20 FPS
            break;
        default:
            updateIntervalMs = 100;
    }
}
