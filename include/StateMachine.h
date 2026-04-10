#ifndef STATEMACHINE_H
#define STATEMACHINE_H

#include "GameState.h"

class StateMachine {
public:
    StateMachine();
    
    // 设置新状态
    void SetState(GameState newState);
    
    // 获取当前状态
    GameState GetState() const;
    
    // 检查状态转移是否允许
    bool IsTransitionAllowed(GameState from, GameState to) const;

private:
    GameState currentState;
};

#endif
