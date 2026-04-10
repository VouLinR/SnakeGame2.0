#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include "Snake.h"
#include "Food.h"

class SaveSystem {
public:
    static void Save(const std::deque<Point>& snake, Point food, int score, Direction dir);
    static bool Load(std::deque<Point>& snake, Point& food, int& score, Direction& dir);
};

#endif