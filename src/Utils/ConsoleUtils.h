#pragma once
#include <windows.h>
#include <iostream>
#include <conio.h>
#include "FileUtils.h"

struct canvas_size{
    int xlen, ylen;
};

struct position{
    int x, y;
};

enum Color {
    BLACK = 0,
    DARK_BLUE = 1,
    DARK_GREEN = 2,
    DARK_CYAN = 3,
    DARK_RED = 4,
    DARK_MAGENTA = 5,
    DARK_YELLOW = 6,
    LIGHT_GRAY = 7,
    DARK_GRAY = 8,
    BLUE = 9,
    GREEN = 10,
    CYAN = 11,
    RED = 12,
    MAGENTA = 13,
    YELLOW = 14,
    WHITE = 15
};

void show_cursor(bool show);
void cursor_move(int x, int y);
void paint_info(int x, int y, std::string info, int color);
void paint_info(int x, int y, int info, int color);
void paint_info(int x, int y, std::string info, int color, int delay_time);
canvas_size get_console_size();
void wait_until_kbhit();
void clear();

void enable_mouse_input();
void forbid_mouse_input();
position get_mouse_position();