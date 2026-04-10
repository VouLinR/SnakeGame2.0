#include "Game.h"
#include "SaveSystem.h"
#include <thread>
#include <chrono>
#include <iostream>
#include <conio.h>
#include <string>

Game::Game()
    : snake()
    , food()
    , renderer()
    , saveSystem()
    ,timeSystem(2) // 默认中速
    ,stateMachine()
    , score(0)
    , currentDir(Direction::LEFT)
    , savemessage(0){
    food.Generate(snake.GetBody());
}

void Game::Update() {
    if (stateMachine.GetState() != GameState::RUNNING) {
        return;
    }
    
    Point head = snake.GetBody().front();
    if (head == food.GetPos()) {
        snake.Grow();
        food.Generate(snake.GetBody());
        score += 10;
    } else {
        snake.Move();
    }

    if (snake.CheckWallCollision() || snake.CheckSelfCollision()) {
        stateMachine.SetState(GameState::GAME_OVER);
    }
}

void Game::Render() {
    renderer.Clear();

    // 画边界
    for (int x = 0; x < MAP_WIDTH; ++x) {
        renderer.DrawPoint(x, 0, '#',8);
        renderer.DrawPoint(x, HEIGHT - 1, '#',8);
    }
    for (int y = 0; y < HEIGHT; ++y) {
        renderer.DrawPoint(0, y, '#',8);
        renderer.DrawPoint(MAP_WIDTH - 1, y, '#',8);
    }

    renderer.DrawPoint(food.GetPos().x, food.GetPos().y, '$',14);
    bool isHead = true;
    for (const auto& p : snake.GetBody()) {
       if (isHead) {
           renderer.DrawPoint(p.x, p.y, '@', 12);      
           isHead = false;
        } else {
           renderer.DrawPoint(p.x, p.y, 'O', 10);  
        }
    }

    int uiX = MAP_WIDTH + 2;
    renderer.DrawString(uiX, 1, "====================");
    renderer.DrawString(uiX, 3, "   SNAKE GAME");
    renderer.DrawString(uiX, 5, " SCORE : " + std::to_string(score));
    renderer.DrawString(uiX, 6, " LEVEL : " + std::to_string(score / 50 + 1));
    renderer.DrawString(uiX, 8, "--------------------");
    renderer.DrawString(uiX, 9, " CONTROLS:");
    renderer.DrawString(uiX, 10, " [W,A,S,D] Move");
    renderer.DrawString(uiX, 11, " [V]       Save");
    renderer.DrawString(uiX, 12, " [L]       Load");
    renderer.DrawString(uiX, 13, " [P]       Pause");
    renderer.DrawString(uiX, 14, " [Q]       Quit");
    renderer.DrawString(uiX, 15, " [1/2/3]   Speed");

    std::string speedLabel = " SPEED: ";
    if (timeSystem.GetGameSpeed() == 1) {
        speedLabel += "1---SLOW";
    } else if (timeSystem.GetGameSpeed() == 2) {
        speedLabel += "2---NORMAL";
    } else {
        speedLabel += "3---FAST";
    }
    renderer.DrawString(uiX, 16, speedLabel);
    renderer.DrawString(uiX, 17, "====================");

    if (stateMachine.GetState() == GameState::PAUSED) {
        renderer.DrawString(uiX, 18, "PAUSED - Press P to resume");
    }
    if(stateMachine.GetState() == GameState::SAVE) {
        renderer.DrawString(uiX, 19, "GAME SAVED!",14);
        savemessage--;
    }

    renderer.Display();
}

void Game::Run() {
    system("chcp 65001 > nul");
    
     std::cout << "\n========== SNAKE GAME SPEED ==========" << std::endl;
    std::cout << "[1] SLOW   (200ms) " << std::endl;
    std::cout << "[2] NORMAL (100ms) " << std::endl;
    std::cout << "[3] FAST   (50ms)  " << std::endl;
    std::cout << "Choose speed [1-3] (default: 2): ";
    
    int selectedSpeed = 2;  // 默认中速
    if (std::cin.peek() != '\n') {  // 如果用户输入了东西
        std::cin >> selectedSpeed;
        if (selectedSpeed < 1 || selectedSpeed > 3) {
            selectedSpeed = 2;
        }
    }
    std::cin.ignore();  // 清除输入缓冲

    timeSystem.SetGameSpeed(selectedSpeed);
    
    std::cout << "Starting game at speed " << selectedSpeed << "...\n" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    system("cls");  // 清屏开始游戏

    bool wantToPlayAgain = true;

        while (wantToPlayAgain) {
        // --- 每次重新开始前，重置游戏状态 ---
        stateMachine.SetState(GameState::RUNNING);
        score = 0;
        currentDir = Direction::LEFT;
        snake = Snake(); // 调用构造函数重置蛇
        food.Generate(snake.GetBody());

        // 游戏主循环
        while (stateMachine.GetState() != GameState::GAME_OVER && 
               stateMachine.GetState() != GameState::EXIT) {
                // 1. 输入采集（高频，不阻塞）
            inputSystem.ProcessInput();

                        // 处理速度切换命令（1/2/3）
            int speedCmd = inputSystem.GetSpeedCommand();
            if (speedCmd >= 1 && speedCmd <= 3) {
                timeSystem.SetGameSpeed(speedCmd);
                inputSystem.ClearSpeedCommand();
            }
            // 检查特殊命令（与游戏状态无关）
            Direction specialCmd = inputSystem.GetSpecialCommand();
            if (specialCmd != Direction::NONE) {
                 if (specialCmd == Direction::QUIT) {
                    stateMachine.SetState(GameState::EXIT);
                    inputSystem.ClearSpecialCommand();
                    return;
                }
                 if (specialCmd == Direction::PAUSE) {
                    GameState current = stateMachine.GetState();
                    if (current == GameState::RUNNING) {
                        stateMachine.SetState(GameState::PAUSED);
                    } else if (current == GameState::PAUSED) {
                        stateMachine.SetState(GameState::RUNNING);
                    }
                    inputSystem.ClearSpecialCommand();
                } else if (specialCmd == Direction::SAVE) {
                    saveSystem.Save(snake.GetBody(), food.GetPos(), score, currentDir);
                    savemessage = 20;  // 设置保存消息标志
                    inputSystem.ClearSpecialCommand();
                } else if (specialCmd == Direction::LOAD) {
                    std::deque<Point> tempBody;
                    Point tempFood;
                    int tempScore;
                    Direction tempDir;
                    if (saveSystem.Load(tempBody, tempFood, tempScore, tempDir)) {
                        snake.Reset(tempBody, tempDir);
                        food.SetPos(tempFood);
                        score = tempScore;
                        currentDir = tempDir;
                        inputSystem.SetCurrentDirection(tempDir);
                    }
                    inputSystem.ClearSpecialCommand();
                }
            }
                        // 处理方向输入（只在运行时）
            if (stateMachine.GetState() == GameState::RUNNING) {
                Direction nextDir = inputSystem.GetNextDirection();
                if (nextDir != Direction::NONE) {
                    snake.ChangeDirection(nextDir);
                    currentDir = nextDir;
                    inputSystem.SetCurrentDirection(nextDir);  // 应用输入
                }
            }
            if (timeSystem.ShouldUpdate()) {
             Update();
             timeSystem.RecordTime();
            }
            Render();
        }

        // 游戏结束后的处理
        renderer.Clear();
        renderer.Display();
        
        // 清空之前的按键缓存
        while (_kbhit()) { _getch(); }
        
        if (stateMachine.GetState() == GameState::GAME_OVER) {
           std::cout << "\n========== GAME OVER ==========" << std::endl;
           std::cout << "Final Score: " << score << std::endl;
           std::cout << "-------------------------------" << std::endl;
           std::cout << "Restart? (Y/N): ";

           while (true) {
                if (_kbhit()) {
                    char choice = tolower(_getch());
                    if (choice == 'y') {
                        wantToPlayAgain = true;
                        system("cls"); // 清屏，准备下一局
                        break;
                    } else if (choice == 'n') {
                        wantToPlayAgain = false;
                        break;
                    }
                }
            }
        }
    }

    std::cout << "\nThanks for playing! Goodbye!" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));
}
