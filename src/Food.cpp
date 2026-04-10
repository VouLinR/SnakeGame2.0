#include "Food.h"
#include <cstdlib>
#include <ctime>

Food::Food() {
    srand(static_cast<unsigned int>(time(NULL)));
}

void Food::Generate(const std::deque<Point>& snakeBody) {
    bool onSnake;
    do {
        onSnake = false;
        // 确保生成在 [1, MAP_WIDTH-2] 之间，避开坐标0和边界墙
        pos.x = rand() % (MAP_WIDTH - 2) + 1;
        pos.y = rand() % (HEIGHT - 2) + 1;
        
        for (const auto& segment : snakeBody) {
            if (segment == pos) {
                onSnake = true;
                break;
            }
        }
    } while (onSnake);
}