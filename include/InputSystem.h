#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include "Config.h"

class InputSystem {
public:
    InputSystem();
    
    // 处理所有待输入，采用"最新合法输入覆盖策略"
    void ProcessInput();
    
    // 获取下一帧应该移动的方向
    Direction GetNextDirection() const;
    
    // 获取当前蛇实际正在朝向的方向
    Direction GetCurrentDirection() const;
    
    // 设置当前方向（当应用输入时）
    void SetCurrentDirection(Direction dir);
    
    // 获取特殊命令（QUIT, PAUSE, SAVE, LOAD）
    Direction GetSpecialCommand() const;
    
    // 清空特殊命令缓冲（处理后要清空）
    void ClearSpecialCommand();
    
    // 获取速度命令 1/2/3，返回 0 表示无速度命令
    int GetSpeedCommand() const;
    
    // 清空速度命令缓冲
    void ClearSpeedCommand();

private:
    Direction nextDirection;        // 缓存的下一帧方向
    Direction currentDirection;     // 蛇当前正在朝向的方向
    Direction lastSpecialCommand;   // 最后一个特殊命令（QUIT/PAUSE/SAVE/LOAD）
    int lastSpeedCommand;           // 最后一个速度命令（1/2/3），0 表示无
    
    // 检查两个方向是否为 180° 反向
    bool IsOpposite(Direction input, Direction current) const;
    
    // 从键盘读入一个方向，返回 NONE 表示无有效输入
    Direction ReadSingleInput();
};

#endif
