#include "core/Board.h"
#include <fstream>
#include "utils/FileUtils.h"
#include "utils/ConsoleUtils.h"
#include "config/KeyboardConfig.h"

//初始化board
void board::init_board(){
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 20; j++)
            grid[i][j] = 0;
}

//创建board类
board::board(){
    init_board();
}

//判断当前操作是否合法
bool board::operation_available(block_set new_block_set){
    for (int i = 0; i < 4; i++){
        if (new_block_set.block_pos[i][0] < 0)
            return false;
        if (new_block_set.block_pos[i][1] >= 20)
            return false;
        if (new_block_set.block_pos[i][1] < 0)
            return false;
        if (new_block_set.block_pos[i][0] >= 10)
            return false;
        if (grid[new_block_set.block_pos[i][0]][new_block_set.block_pos[i][1]] != 0){
            write_in_logs("Touch the block in this pos:", get_filepath("DebugLogs"));
            write_pos_in_logs(new_block_set.block_pos[i][0], new_block_set.block_pos[i][1], get_filepath("DebugLogs"));
            return false;}
    }
    return true;
}

//从(x,y)处开始绘制游戏面板
void board::draw_board(int x, int y) {
    show_cursor(false); 
    
    std::ifstream file(get_filepath("BoardInfo"));

    std::string line;
    int row = y;

    std::getline(file, line);
    std::getline(file, line);
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        paint_info(x, row, line, WHITE);
        row++;
        
        if (row > 50) break;
    }

    file.close();
}

//从BoardInfo文件中读取Board大小
canvas_size get_board_size(){
    std::ifstream file(get_filepath("BoardInfo"));

    canvas_size tmp_size;
    file >> tmp_size.xlen >> tmp_size.ylen;

    file.close();

    return tmp_size;
}

//从BoardInfo文件中读取Game区域起始位置
canvas_size get_game_position(){
    std::ifstream file(get_filepath("BoardInfo"));

    canvas_size tmp_size;
    file >> tmp_size.xlen >> tmp_size.ylen;
    file >> tmp_size.xlen >> tmp_size.ylen;

    file.close();

    return tmp_size;
}

//在终端(x,y)处以color颜色(背景颜色)绘制方块
void board::draw_block(int x, int y, int color){
    paint_info(x, y, "  ", color*16);
    return;
}

//清除终端(x,y)处的方块
void board::clear_block(int x, int y){
    board::draw_block(x, y, BLACK);
}

//更新面板(x,y)处的信息
void board::update_info(int x, int y, int color){
    grid[x][y] = color;
    return;
}

//检查第column列是否全部被填满
bool board::whole_row_have_block(int row){
    bool flag = true;
    for (int i = 0; i < 10; i++){
        flag = flag && (grid[i][row] != 0);
    }
    return flag;
}

//将from_row数据赋值到to_row
void board::update_board_by_row(int from_row, int to_row){
    for (int i = 0; i < 10; i++){
        grid[i][to_row] = grid[i][from_row];
    }
    return;
}

//返回(x,y)方块的颜色
int board::report_block_color(int x, int y){
    return grid[x][y];
}

//在日志中写下grid的情况
void board::report_grid_in_logs(std::string file_path){
    std::ofstream file(file_path, std::ios::app);
    if (file.is_open()) {
        file << get_system_time() << std::endl;
        for (int i = 0; i < 20; i++){
            for (int j = 0; j < 10; j++){
                file << grid[j][i] << " ";
            }
            file << std::endl;
        }
    }
    return;
}