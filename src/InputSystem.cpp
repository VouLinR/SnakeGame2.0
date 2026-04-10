#include "InputSystem.h"
#include <conio.h>
#include <ctype.h>

InputSystem::InputSystem()
    : nextDirection(Direction::NONE)
    , currentDirection(Direction::LEFT)
    , lastSpecialCommand(Direction::NONE)
    , lastSpeedCommand(0) {
}

void InputSystem::ProcessInput() {
    
    while (_kbhit()) {
        Direction input = ReadSingleInput();
        
        // 特殊命令（与方向无关）
        if (input == Direction::QUIT || input == Direction::PAUSE || 
            input == Direction::SAVE || input == Direction::LOAD) {
            lastSpecialCommand = input;
            return;  // 特殊命令立即返回，不继续处理
        }
        
        // 过滤无效输入
        if (input == Direction::NONE || input == Direction::STOP) {
            continue; 
        }

         if (!IsOpposite(input, currentDirection)) {
            nextDirection = input;  // 只保留最后一个合法方向
        }
    }
}

Direction InputSystem::GetNextDirection() const {
    return nextDirection;
}

Direction InputSystem::GetCurrentDirection() const {
    return currentDirection;
}

void InputSystem::SetCurrentDirection(Direction dir) {
    if (dir != Direction::NONE && dir != Direction::STOP &&
        dir != Direction::QUIT && dir != Direction::PAUSE &&
        dir != Direction::SAVE && dir != Direction::LOAD) {
        currentDirection = dir;
        nextDirection = Direction::NONE;  // 应用后清空下一帧的缓存
    }
}

Direction InputSystem::GetSpecialCommand() const {
    return lastSpecialCommand;
}

void InputSystem::ClearSpecialCommand() {
    lastSpecialCommand = Direction::NONE;
}

int InputSystem::GetSpeedCommand() const {
    return lastSpeedCommand;
}

void InputSystem::ClearSpeedCommand() {
    lastSpeedCommand = 0;
}

bool InputSystem::IsOpposite(Direction input, Direction current) const {
    // 检查是否为 180° 反向
    if (current == Direction::UP && input == Direction::DOWN) return true;
    if (current == Direction::DOWN && input == Direction::UP) return true;
    if (current == Direction::LEFT && input == Direction::RIGHT) return true;
    if (current == Direction::RIGHT && input == Direction::LEFT) return true;
    return false;
}

Direction InputSystem::ReadSingleInput() {
    int ch = _getch();
    
    // 处理 Windows 方向键前缀（0 或 224）
    if (ch == 0 || ch == 224) {
        int extKey = _getch();  // 读取扩展码
        // 方向键扩展码：72=UP, 80=DOWN, 75=LEFT, 77=RIGHT
        switch (extKey) {
            case 72:  return Direction::UP;
            case 80:  return Direction::DOWN;
            case 75:  return Direction::LEFT;
            case 77:  return Direction::RIGHT;
            default:  return Direction::NONE;
        }
    }
    
    // 处理字母和功能键
    switch (tolower(ch)) {
        case 'w': return Direction::UP;
        case 's': return Direction::DOWN;
        case 'a': return Direction::LEFT;
        case 'd': return Direction::RIGHT;
        case 'q': return Direction::QUIT;
        case 'p': return Direction::PAUSE;
        case 'v': return Direction::SAVE;
        case 'l': return Direction::LOAD;
        case '1':
            lastSpeedCommand = 1;
            return Direction::STOP;
        case '2':
            lastSpeedCommand = 2;
            return Direction::STOP;
        case '3':
            lastSpeedCommand = 3;
            return Direction::STOP;
        default:  return Direction::NONE;
    }
}
