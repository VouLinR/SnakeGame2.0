#ifndef GAME_H
#define GAME_H

#include "Snake.h"
#include "Food.h"
#include "Renderer.h"
#include "SaveSystem.h"
#include "TimeSystem.h"
#include "InputSystem.h"
#include "StateMachine.h"
#include "GameState.h"
#include "Config.h"

class Game {
public:
    Game();
    void Run();      // 主循环
    void Update();   // 逻辑更新
    void Render();   // 渲染界面

private:
    Snake snake;
    Food food;
    Renderer renderer;
    SaveSystem saveSystem;
    int score;
    //bool isGameOver;
    //bool isPaused;
    Direction currentDir;
    TimeSystem timeSystem;
    InputSystem inputSystem;
    StateMachine stateMachine;
    int savemessage;
};

#endif