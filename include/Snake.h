#ifndef SNAKE_H
#define SNAKE_H

#include <deque>
#include "Config.h"

class Snake {
public:
    Snake();
    void Move(); 
    void Grow(); 
    void ChangeDirection(Direction newDir);
    
    const std::deque<Point>& GetBody() const { return body; }
    bool CheckSelfCollision() const;
    bool CheckWallCollision() const;

    // 增加这个函数，用于读取存档后重置蛇的状态
    void Reset(const std::deque<Point>& newBody, Direction newDir) {
         body = newBody;
         dir = newDir;
    }

private:
    std::deque<Point> body;
    Direction dir;
};

#endif