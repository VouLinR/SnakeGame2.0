#ifndef FOOD_H
#define FOOD_H

#include <deque>
#include "Config.h"

class Food {
public:
    Food();
    void Generate(const std::deque<Point>& snakeBody); // 传入蛇身以避开
    Point GetPos() const { return pos; }
    // 增加这个函数，用于读取存档后设置食物位置
    void SetPos(Point p) {
         pos = p;
    }

private:
    Point pos;
};

#endif