#pragma once
#include <windows.h>
#include <string>
#include <fstream>
#include "../Utils/FileUtils.h"
#include "../Utils/ConsoleUtils.h"
#include "../Config/KeyboardConfig.h"

const int BOARD_X = 10;
const int BOARD_Y = 20;

const int score_pos[2] = {42, 16};

class board
{
private:
    int grid[10][20];


public:
    void init_board();
    board();

    bool operation_available(block_set new_block_set);
    void draw_board(int x, int y);
    void draw_block(int x, int y, int color);
    void clear_block(int x, int y);
    void update_info(int x, int y, int color);

    bool whole_row_have_block(int row);
    void update_board_by_row(int from_row, int to_row);
    int report_block_color(int x, int y);

    void report_grid_in_logs(std::string file_path);
};

canvas_size get_board_size();
canvas_size get_game_position();