#include "SaveSystem.h"
#include <fstream>
#include <iostream>

void SaveSystem::Save(const std::deque<Point>& snake, Point food, int score, Direction dir) {
    std::ofstream outFile("save_game.txt"); // 保存在当前目录下
    if (!outFile.is_open()) {
        std::cerr << "failed to create save file!" << std::endl;
        return;
    }

    // 1. 保存分数和方向
    outFile << score << "\n";
    outFile << (int)dir << "\n";

    // 2. 保存食物坐标
    outFile << food.x << " " << food.y << "\n";

    // 3. 保存蛇身长度和每个节点的坐标
    outFile << snake.size() << "\n";
    for (const auto& p : snake) {
        outFile << p.x << " " << p.y << " ";
    }

    outFile.close();
    std::cout << "game saved!" << std::endl;
}

bool SaveSystem::Load(std::deque<Point>& snake, Point& food, int& score, Direction& dir) {
    std::ifstream inFile("save_game.txt");
    if (!inFile.is_open()) return false;

    int dirInt;
    size_t snakeSize;

    // 1. 读取分数和方向
    if (!(inFile >> score >> dirInt)) return false;
    dir = static_cast<Direction>(dirInt);

    // 2. 读取食物
    if (!(inFile >> food.x >> food.y)) return false;

    // 3. 读取蛇身
    if (!(inFile >> snakeSize)) return false;
    snake.clear();
    for (size_t i = 0; i < snakeSize; ++i) {
        Point p;
        inFile >> p.x >> p.y;
        snake.push_back(p);
    }

    inFile.close();
    return true;
}