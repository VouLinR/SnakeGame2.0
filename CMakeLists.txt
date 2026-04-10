cmake_minimum_required(VERSION 3.10)
project(SnakeGame)

# 设置 C++17 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件目录
include_directories(include)

# 搜集所有源文件
file(GLOB SOURCES "src/*.cpp")

# 生成可执行文件
add_executable(SnakeGame ${SOURCES})

# MinGW 需要链接的 Windows 基础库
if(WIN32)
    target_link_libraries(SnakeGame -lkernel32 -luser32)
    target_link_libraries(SnakeGame kernel32)
endif()