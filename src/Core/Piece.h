#pragma once
#include "../Utils/FileUtils.h"
#include "../Utils/ConsoleUtils.h"
#include "../Config/KeyboardConfig.h"

const int TYPE_OF_PIECE = 7;

class piece
{
private:
    int type;//长条:0, T形:1, 方块:2, Z形:3, S形:4, 7形: 5, 厂形:6 
    int pos[2];
    int rotate_type;
    int rotate_type_num;
    int other_block[4][3][2];//other_block[][][0] for dx, other_block[][][1] for dy

    void init_block(int block_type);

public:
    bool move;
    int color;

    piece();

    void create_new_piece(int block_type, int posx, int posy);
    void rotate(int num);
    void go_left();
    void go_right();
    void go_down();
    void go_up();
    int report_type();
    block_set report_block_pos();
};