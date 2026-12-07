#pragma once

#include <string>
#include "utils/ConsoleUtils.h"

#pragma comment(lib, "shell32.lib")

void game_start();

void output_start_info(int mid_pos);
bool adjust_terminal_size(canvas_size console, canvas_size game_board);
void note_not_to_adjust_console(int mid_pos);

void menu_init(int x, int y, int mid);

void output_info(int mid_pos, int row, std::string info, int output_delay_time);
void output_info(int mid_pos, int row, std::string info, int output_delay_time, int color);
void output_info(int mid_pos, int row, std::string info, int output_delay_time, bool& skip);
void output_info(int mid_pos, int row, std::string info, int output_delay_time, int color, bool& skip);