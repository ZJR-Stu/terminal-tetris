cmake_minimum_required(VERSION 3.15)
project(terminal-tetris LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(DEBUG "调试模式" OFF)

add_executable(terminal-tetris 
    src/utils/ConsoleUtils.cpp 
    src/utils/FileUtils.cpp 
    src/utils/ini-tools/ini-tools.cpp

    src/config/KeyboardConfig.cpp 

    src/core/Board.cpp 
    src/core/Piece.cpp 

    src/game/Game.cpp 
    src/game/GameLoop.cpp 
    src/game/GameMenu.cpp 
)
target_include_directories(terminal-tetris PRIVATE include)

if(ENABLE_DEBUG)
    target_sources(terminal-tetris PRIVATE
        src/debug.cpp
    )
else()
    target_sources(terminal-tetris PRIVATE
        src/main.cpp
    )
endif()

if(MSVC)
    target_compile_options(terminal-tetris PRIVATE /W4 /utf-8)
else()
    target_compile_options(terminal-tetris PRIVATE -Wall -Wextra)
endif()
