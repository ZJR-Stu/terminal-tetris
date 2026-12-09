#pragma once
#include <ctime>

#include "core/Board.h"
#include "core/Piece.h"

const int down_delay[5] = {1000, 700, 400, 200, 100};
const int down_delay_score[4] = {1000, 5000, 40000, 100000};
const int frame_time = 20;

enum Operation{
    ROTATE = 0,
    LEFT = 1,
    RIGHT = 2,
    DOWN = 3,
    FASTDOWN = 4,
    PAUSE = 5,
};

class Game {
    canvas_size game_board_size;
    canvas_size console_size;
    canvas_size game_position;
    Board game_board;
    Piece game_piece;
    int start_x, start_y;
    clock_t last_update_time;
    clock_t timer;
    int m_score;
    bool running;

public:
    void init();

    canvas_size getGameBoardSize() const { return game_board_size; }
    canvas_size getConsoleSize() const { return console_size; }
    canvas_size getGamePosition() const { return game_position; }
    int getStartX() const { return start_x; }
    int getStartY() const { return start_y; }

    int get_down_delay_time(int score);
    void update_game(bool &block_botton, bool &changed_flag);

    void keyboard_input(Piece &gm_piece, Board &gm_board, bool &flag, bool &pause, bool &block_botton);
    bool move_available(Piece &gm_piece, Board &gm_board);
    void input_handle(char op, Piece &gm_piece, Board &gm_board, bool &flag, bool &pause, bool &block_botton);
    bool generate_new_piece(int &next_block_type);
    int cal_game_board_pos_x(int x);
    int cal_game_board_pos_y(int y);

    void pause_handle();
    void pause_symbol();
    void pause_symbol_clear();

    void update_board_from_piece(Board &gm_board);
    void draw_piece_block_set(block_set piece_block_set, int color);
    void clear_piece_block_set(block_set piece_block_set);
    void eliminate_board_block();
    void redraw_the_board();

    void update_score();
    void update_next_block(int block_type);

    void game_end(int x, int y);

    Game();

    void game_loop();
};