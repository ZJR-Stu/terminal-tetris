#pragma once

#include <string>
#include "utils/ConsoleUtils.h"

#pragma comment(lib, "shell32.lib")

void gameStart();

void outputStartnfo(int mid_pos);
bool adjustTerminalSize(CanvasSize console, CanvasSize gameBoard);
void noteNotToAdjustConsoleSize(int mid_pos);

void menuInit(int x, int y, int mid);

void outputInfo(int mid_pos, int row, std::string info, int output_delay_time);
void outputInfo(int mid_pos, int row, std::string info, int output_delay_time, int color);
void outputInfo(int mid_pos, int row, std::string info, int output_delay_time, bool& skip);
void outputInfo(int mid_pos, int row, std::string info, int output_delay_time, int color, bool& skip);