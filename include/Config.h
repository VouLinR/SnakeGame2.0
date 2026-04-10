#ifndef CONFIG_H
#define CONFIG_H

const int MAP_WIDTH = 40;
const int UI_WIDTH = 20;
const int WIDTH = MAP_WIDTH + UI_WIDTH; 
const int HEIGHT = 20;
const int FRAME_RATE = 100;

struct Point {
    int x, y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

enum class Direction { UP, DOWN, LEFT, RIGHT, NONE,STOP, QUIT, SAVE, LOAD, PAUSE };

#endif