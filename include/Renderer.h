#ifndef RENDERER_H
#define RENDERER_H
#define RED_COLOR 12
#define YELLOW_COLOR 14
#define WHITE_COLOR 7
#define GREEN_COLOR 10
#define BLUE_COLOR 9
#define GRAY_COLOR 8

#include <windows.h>
#include "Config.h"
#include <string>

class Renderer {
public:
    Renderer();
    void Clear();
    void DrawPoint(int x, int y, char c,WORD color=7);
    void DrawString(int x, int y, const std::string& str,WORD color=7);  // 加这一行
    void Display();

private:
    HANDLE hOut;
    char buffer[WIDTH * HEIGHT];
    WORD colorBuffer[WIDTH * HEIGHT];  
    DWORD bytesWritten;
};

#endif