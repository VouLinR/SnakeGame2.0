#include "Renderer.h"
#include "Config.h"
#include <windows.h>
#include <string>
#include <iostream>

Renderer::Renderer() {
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    // 设置Console缓冲区大小
    COORD bufferSize = {WIDTH, HEIGHT};
    SetConsoleScreenBufferSize(hOut, bufferSize);
    // 设置Console窗口显示区域
    SMALL_RECT rect = {0, 0, WIDTH - 1, HEIGHT - 1};
    SetConsoleWindowInfo(hOut, TRUE, &rect);
    // 隐藏光标
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);
}
  
void Renderer::Clear() {
    for (int i = 0; i < WIDTH * HEIGHT; ++i) {
        buffer[i] = ' ';
        colorBuffer[i] = 7;  // 默认颜色
    }
}

void Renderer::DrawPoint(int x, int y, char c,WORD color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        int index = y * WIDTH + x;
        buffer[index] = c;
        colorBuffer[index] = color;
    }
}

void Renderer::DrawString(int x, int y, const std::string& str,WORD color) {
    for (size_t i = 0; i < str.length(); ++i) {
        DrawPoint(x + (int)i, y, str[i], color);
    }
}

void Renderer::Display() {
    // 逐行写入，确保正确换行
    for (int y = 0; y < HEIGHT; ++y) {
        COORD pos = {0, (SHORT)y};
        WriteConsoleOutputCharacterA(hOut, &buffer[y * WIDTH], WIDTH, pos, &bytesWritten);
        WriteConsoleOutputAttribute(hOut, &colorBuffer[y * WIDTH], WIDTH, pos, &bytesWritten);
    }
}