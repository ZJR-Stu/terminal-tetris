cmake_minimum_required(VERSION 3.15)
project(tetris LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(DEBUG "调试模式" OFF)

add_executable(tetris 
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
target_include_directories(tetris PRIVATE include)

set_target_properties(tetris PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY         "${CMAKE_SOURCE_DIR}/tetris"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${CMAKE_BINARY_DIR}/debug"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/tetris"
)

if(DEBUG)
    target_sources(tetris PRIVATE
        src/debug.cpp
    )
else()
    target_sources(tetris PRIVATE
        src/main.cpp
    )
endif()

if(MSVC)
    target_compile_options(tetris PRIVATE /W4 /utf-8)
else()
    target_compile_options(tetris PRIVATE -Wall -Wextra)
endif()
