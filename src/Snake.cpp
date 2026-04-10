#include "Snake.h"
#include "Config.h"
#include <deque>
#include <algorithm>
#include <iostream>
#include <windows.h>
#include <conio.h>

Snake::Snake() {
    // 初始蛇身：[0]是头，坐标递减，确保它们挨在一起
    body.push_back({10, 10}); // 头
    body.push_back({11, 10}); // 身
    body.push_back({12, 10}); // 尾
    dir = Direction::LEFT;    
}

void Snake::Move() {
    Point nextHead = body.front(); // 获取当前的头

    // 根据方向计算新头的位置
    switch (dir) {
        case Direction::UP:    nextHead.y--; break;
        case Direction::DOWN:  nextHead.y++; break;
        case Direction::LEFT:  nextHead.x--; break;
        case Direction::RIGHT: nextHead.x++; break;
    }

    body.push_front(nextHead); // 塞入新头
    body.pop_back();           // 删掉旧尾
}
void Snake::ChangeDirection(Direction newDir) {
    // 禁止180度掉头（经典贪吃蛇规则）
    if (dir == Direction::UP && newDir == Direction::DOWN) return;
    if (dir == Direction::DOWN && newDir == Direction::UP) return;
    if (dir == Direction::LEFT && newDir == Direction::RIGHT) return;
    if (dir == Direction::RIGHT && newDir == Direction::LEFT) return;
    dir = newDir;
}

bool Snake::CheckWallCollision() const {
    Point head = body.front();
    return (head.x <= 0 || head.x >= MAP_WIDTH-1 || head.y <= 0 || head.y >= HEIGHT-1);
}

bool Snake::CheckSelfCollision() const {
    Point head = body.front();
    // 检查头是否与身体其他部分碰撞
    for (size_t i = 1; i < body.size(); ++i) {
        if (head == body[i]) {
            return true;  // 检测到碰撞
        }
    }
    return false;  // 没有碰撞
}

void Snake::Grow() {
    Point nextHead = body.front();
    switch (dir) {
        case Direction::UP:    nextHead.y--; break;
        case Direction::DOWN:  nextHead.y++; break;
        case Direction::LEFT:  nextHead.x--; break;
        case Direction::RIGHT: nextHead.x++; break;
    }
    body.push_front(nextHead); // 变长了！
}