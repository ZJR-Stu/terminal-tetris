#pragma once

#include "GameLoop.h"
#include "GameMenu.h"
#include "../Utils/ConsoleUtils.h"
#include "../Utils/FileUtils.h"

#include <windows.h>
#include <Shellapi.h>
#pragma comment(lib, "shell32.lib")

void game_start();

void output_start_info(int mid_pos);
bool adjust_terminal_size(canvas_size console, canvas_size game_board);
void note_not_to_adjust_console(int mid_pos);

void menu_init(int x, int y, int mid);

void output_info(int mid_pos, int row, std::string info, int output_delay_time);
void output_info(int mid_pos, int row, std::string info, int output_delay_time, int color);