#include "core/Piece.h"
#include "utils/ConsoleUtils.h"

void Piece::init_block(int block_type){
    if(block_type == 0){ //长条形
        rotate_type = 2;

        other_block[0][0][0] = 0, other_block[0][0][1] = -1;
        other_block[0][1][0] = 0, other_block[0][1][1] = 1;
        other_block[0][2][0] = 0, other_block[0][2][1] = 2;

        other_block[1][0][0] = 1, other_block[1][0][1] = 0;
        other_block[1][1][0] = -2, other_block[1][1][1] = 0;
        other_block[1][2][0] = -1, other_block[1][2][1] = 0;

        color = DARK_GREEN;
    }
        
    if(block_type == 1){ //T形
        rotate_type = 4;

        other_block[0][0][0] = -1, other_block[0][0][1] = 0;
        other_block[0][1][0] = 0, other_block[0][1][1] = -1;
        other_block[0][2][0] = 0, other_block[0][2][1] = 1;

        other_block[1][0][0] = -1, other_block[1][0][1] = 0;
        other_block[1][1][0] = 0, other_block[1][1][1] = 1;
        other_block[1][2][0] = 1, other_block[1][2][1] = 0;

        other_block[2][0][0] = 0, other_block[2][0][1] = 1;
        other_block[2][1][0] = 0, other_block[2][1][1] = -1;
        other_block[2][2][0] = 1, other_block[2][2][1] = 0;

        other_block[3][0][0] = -1, other_block[3][0][1] = 0;
        other_block[3][1][0] = 0, other_block[3][1][1] = -1;
        other_block[3][2][0] = 1, other_block[3][2][1] = 0;

        color = DARK_BLUE;
    }
        
    if(block_type == 2){ //方块形
        rotate_type = 1;

        other_block[0][0][0] = 0, other_block[0][0][1] = -1;
        other_block[0][1][0] = -1, other_block[0][1][1] = 0;
        other_block[0][2][0] = -1, other_block[0][2][1] = -1;

        color = DARK_YELLOW;
    }
        
    if(block_type == 3){ //S形
        rotate_type = 2;

        other_block[0][0][0] = 0, other_block[0][0][1] = -1;
        other_block[0][1][0] = 1, other_block[0][1][1] = 0;
        other_block[0][2][0] = 1, other_block[0][2][1] = 1;

        other_block[1][0][0] = -1, other_block[1][0][1] = 0;
        other_block[1][1][0] = 0, other_block[1][1][1] = -1;
        other_block[1][2][0] = 1, other_block[1][2][1] = -1;

        color = DARK_CYAN;
    }
        
    if(block_type == 4){ //Z形
        rotate_type = 2;

        other_block[0][0][0] = 0, other_block[0][0][1] = 1;
        other_block[0][1][0] = 1, other_block[0][1][1] = 0;
        other_block[0][2][0] = 1, other_block[0][2][1] = -1;

        other_block[1][0][0] = -1, other_block[1][0][1] = 0;
        other_block[1][1][0] = 0, other_block[1][1][1] = 1;
        other_block[1][2][0] = 1, other_block[1][2][1] = 1;

        color = DARK_GRAY;
    }
        
    if(block_type == 5){ //厂形
        rotate_type = 4;

        other_block[0][0][0] = -1, other_block[0][0][1] = 0;
        other_block[0][1][0] = 1, other_block[0][1][1] = 0;
        other_block[0][2][0] = -1, other_block[0][2][1] = -1;

        other_block[1][0][0] = 0, other_block[1][0][1] = 1;
        other_block[1][1][0] = 0, other_block[1][1][1] = -1;
        other_block[1][2][0] = -1, other_block[1][2][1] = 1;

        other_block[2][0][0] = -1, other_block[2][0][1] = 0;
        other_block[2][1][0] = 1, other_block[2][1][1] = 0;
        other_block[2][2][0] = 1, other_block[2][2][1] = 1;

        other_block[3][0][0] = 0, other_block[3][0][1] = 1;
        other_block[3][1][0] = 0, other_block[3][1][1] = -1;
        other_block[3][2][0] = 1, other_block[3][2][1] = -1;

        color = DARK_MAGENTA;
    }

        
    if(block_type == 6){ //7形
        rotate_type = 4;

        other_block[0][0][0] = -1, other_block[0][0][1] = 0;
        other_block[0][1][0] = 1, other_block[0][1][1] = 0;
        other_block[0][2][0] = -1, other_block[0][2][1] = 1;

        other_block[1][0][0] = 0, other_block[1][0][1] = 1;
        other_block[1][1][0] = 0, other_block[1][1][1] = -1;
        other_block[1][2][0] = 1, other_block[1][2][1] = 1;

        other_block[2][0][0] = -1, other_block[2][0][1] = 0;
        other_block[2][1][0] = 1, other_block[2][1][1] = 0;
        other_block[2][2][0] = 1, other_block[2][2][1] = -1;

        other_block[3][0][0] = 0, other_block[3][0][1] = 1;
        other_block[3][1][0] = 0, other_block[3][1][1] = -1;
        other_block[3][2][0] = -1, other_block[3][2][1] = -1;

        color = DARK_RED;
    }
}

Piece::Piece(): move(false) {
    return;
}

void Piece::create_new_piece(int block_type, int posx, int posy){
    type = block_type;
    init_block(block_type);
    pos[0] = posx;
    pos[1] = posy;
    rotate_type_num = rand_mod(rotate_type);
    move = true;
}

void Piece::rotate(int num){
    rotate_type_num = (rotate_type_num + num) % rotate_type;
}

void Piece::go_left(){
    pos[0]--;
}

void Piece::go_right(){
    pos[0]++;
}

void Piece::go_down(){
    pos[1]++;
}

void Piece::go_up(){
    pos[1]--;
}

block_set Piece::report_block_pos(){
    block_set tmp;
    tmp.block_pos[0][0] = pos[0], tmp.block_pos[0][1] = pos[1];
    for (int i = 0; i < 3; i++){
        tmp.block_pos[i + 1][0] = pos[0] + other_block[rotate_type_num][i][0];
        tmp.block_pos[i + 1][1] = pos[1] + other_block[rotate_type_num][i][1];
    }
    return tmp;
}

int Piece::report_type(){
    return type;
}