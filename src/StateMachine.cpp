#include "StateMachine.h"

StateMachine::StateMachine()
    : currentState(GameState::RUNNING) {
}

void StateMachine::SetState(GameState newState) {
    if (IsTransitionAllowed(currentState, newState)) {
        currentState = newState;
    }
}

GameState StateMachine::GetState() const {
    return currentState;
}

bool StateMachine::IsTransitionAllowed(GameState from, GameState to) const {
    // 定义允许的状态转移
    switch (from) {
        case GameState::MENU:
            return to == GameState::RUNNING || to == GameState::EXIT;
            
        case GameState::RUNNING:
            return to == GameState::PAUSED || to == GameState::GAME_OVER || to == GameState::EXIT;
            
        case GameState::PAUSED:
            return to == GameState::RUNNING || to == GameState::GAME_OVER || to == GameState::EXIT;
            
         case GameState::GAME_OVER:
            return to == GameState::RUNNING || to == GameState::MENU || to == GameState::EXIT;
            
        case GameState::EXIT:
            return false;  // EXIT 是终态，不能转移
            
        default:
            return false;
    }
}
