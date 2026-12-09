#pragma once
#include <string>

struct CanvasSize{
    int xlen, ylen;
};

struct Position{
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

void showCursor(bool show);
void cursorMove(int x, int y);
void paintInfo(int x, int y, std::string info, int color);
void paintInfo(int x, int y, int info, int color);
void paintInfo(int x, int y, std::string info, int color, int delay_time);
CanvasSize getConsoleSize();
void waitUntilKbhit();
void clearBuffer();
bool keyboardHit();
void clear(int delayTime = 0);

void enableMouseInput();
void forbidMouseInput();
Position getMousePosition();