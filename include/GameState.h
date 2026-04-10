#ifndef GAMESTATE_H
#define GAMESTATE_H

enum class GameState {
    MENU,       // 菜单
    RUNNING,    // 运行中
    PAUSED,     // 暂停
    GAME_OVER,  // 游戏结束
    EXIT,        // 退出
    SAVE
};

#endif
