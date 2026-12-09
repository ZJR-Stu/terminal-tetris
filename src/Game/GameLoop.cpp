#include "game/GameLoop.h"

#include <cmath>
#include <windows.h>
#include <fstream>
#include <conio.h>

#include "core/Piece.h"
#include "core/Board.h"
#include "utils/ConsoleUtils.h"
#include "utils/FileUtils.h"
#include "config/KeyboardConfig.h"

// Game类初始化
void Game::init(){
    game_board_size = get_board_size();
    console_size = get_console_size();
    game_position = get_game_position();
    start_x = (console_size.xlen - game_board_size.xlen) / 2;
    start_y = (console_size.ylen - game_board_size.ylen) / 2;
    running = true;
    last_update_time = 0;
    timer = 0;
    m_score = 0;
    game_board.init_board();
}

//Game类生成函数
Game::Game(){
    init();
}

//游戏主循环函数
void Game::game_loop(){
    game_board.draw_board(start_x, start_y);

    int next_block_type = rand_mod(TYPE_OF_PIECE);
    update_next_block(next_block_type);
    bool flag = generate_new_piece(next_block_type);
    block_set tmp_block_set;
    while(running){
        //标识设置
        bool changed_flag = false;
        bool pause = false;
        bool block_touch_botton = false;
        tmp_block_set = game_piece.report_block_pos();

        //状态更新+更新下落物块
        update_game(block_touch_botton, changed_flag);

        //控件处理
        keyboard_input(game_piece, game_board, changed_flag, pause, block_touch_botton);

        //处理暂停
        if (pause) {
            pause_handle();
        }

        //面板渲染
        if (changed_flag){
            clear_piece_block_set(tmp_block_set);
            draw_piece_block_set(game_piece.report_block_pos(), game_piece.color);
        }

        //处理方块更新
        if (block_touch_botton) {
            update_board_from_piece(game_board); // 将piece同步至board
            flag = generate_new_piece(next_block_type);
            if (!flag) {
                break;
            }
            update_next_block(next_block_type);
            eliminate_board_block();
        }

        // 休眠时间
        Sleep(frame_time);
    }

    game_end(start_x + 4, start_y + 10);
    int digit = (m_score != 0) ? (int)log10(m_score) + 1 : 1;
    paint_info(start_x + 4 + 27 - digit, start_y + 10 + 4, m_score, WHITE);

    wait_until_kbhit();

    return;
}

//处理暂停
void Game::pause_handle(){
    pause_symbol();

    clear_buffer();
    while (true){
        if (_kbhit()) {
            int op = _getch();
            if (op == 'P' || op == 'p') break;
            if (op == 27){
                running = 0;
                break;
            }
        }
        Sleep(frame_time);
    }
    pause_symbol_clear();
    return;
}

//用color绘制一整个传入的block_set
void Game::draw_piece_block_set(block_set piece_block_set, int color){
    for (int i = 0; i < 4; i++){
        game_board.draw_block(cal_game_board_pos_x(piece_block_set.block_pos[i][0]), cal_game_board_pos_y(piece_block_set.block_pos[i][1]), color);
    }
    return;
}

//清除一整个block_set
void Game::clear_piece_block_set(block_set piece_block_set){
    draw_piece_block_set(piece_block_set, BLACK);
    return;
}

//根据分数取当前的下降延迟
int Game::get_down_delay_time(int score){
    if(score <= down_delay_score[0]) {
        return down_delay[0];
    }
    if(score <= down_delay_score[1]) {
        return down_delay[1];
    }
    if(score <= down_delay_score[2]) {
        return down_delay[2];
    }
    if(score <= down_delay_score[3]) {
        return down_delay[3];
    }
    return down_delay[4];
}

//更新游戏状态+控制物块下落
void Game::update_game(bool &block_botton, bool &changed_flag){
    timer = clock();

    if (timer - last_update_time >= get_down_delay_time(m_score)){
        game_piece.go_down();
        changed_flag = true;
        last_update_time = clock();
        if (!game_board.operation_available(game_piece.report_block_pos())){
            game_piece.go_up();
            block_botton = true;
            changed_flag = false;
        }
    }

    return;
}

//处理键盘输入
void Game::keyboard_input(Piece& gm_piece, Board& gm_board, bool &flag, bool &pause, bool &block_botton){
    if(_kbhit()){
        char op = (char)_getch();
        input_handle(op, gm_piece, gm_board, flag, pause, block_botton);
    }
    return;
}

bool Game::move_available(Piece& gm_piece, Board& gm_board){
    return gm_board.operation_available(gm_piece.report_block_pos());
}

//接受来自keyboard_input()传入的键盘输入信息，对信息做出判断
void Game::input_handle(char op, Piece &gm_piece, Board &gm_board, bool &flag, bool &pause, bool &block_botton){
    /*
    //判断用哪个键盘配置文件
    std::string section_name;
    if (read_keyboardconfig_str("User", "Rotate") == "CannotFind") {
        section_name = "Default";
        write_in_logs("Cannot Find User's Keyboard Config, use Default Keyboard Config", get_filepath("DebugLogs"));
    }
    else {
        section_name = "User";
        write_in_logs("Use User's Keyboard Config.", get_filepath("DebugLogs"));
    }
    */
    std::string optmp;
    optmp.push_back(op);

    //处理键盘输入
    if (op == 'a' || op == 'A') {
        gm_piece.go_left();
        flag = true;
        if (!move_available(gm_piece, gm_board)){
            gm_piece.go_right();
            // flag = false;
        }
        return;
    }
    if (op == 'd' || op == 'D') {
        gm_piece.go_right();
        flag = true;
        if (!move_available(gm_piece, gm_board)){
            gm_piece.go_left();
            // flag = false;
        }
        return;
    }
    if (op == 's'  || op == 'S') {
        gm_piece.go_down();
        flag = true;
        if (!move_available(gm_piece, gm_board)){
            gm_piece.go_up();
            // flag = false;
        }
        return;
    }
    if (op == ' ') {
        gm_piece.rotate(1);
        flag = true;
        if (!move_available(gm_piece, gm_board)){
            gm_piece.rotate(3);
            // flag = false;
        }
        return;
    }
    if (op == '\r') {
        gm_piece.go_down();
        while (move_available(gm_piece, gm_board)) {
            gm_piece.go_down();
            flag = true;
        }
        gm_piece.go_up();
        block_botton = true;
        return;
    }
    if (op == 'P' || op == 'p') {
        pause = 1;
        return;
    }
    return;
}

//生成新方块，若可以生成则返回true，无法生成（游戏结束）则返回false
bool Game::generate_new_piece(int &next_block_type){
    //重置计时器
    last_update_time = clock();

    //生成新方块
    game_piece.create_new_piece(next_block_type, 4 + rand_mod(2), 0);
    next_block_type = rand_mod(TYPE_OF_PIECE);

    //防止方块与上边界碰撞
    int down_cnt = 0;
    while(!game_board.operation_available(game_piece.report_block_pos())){
        game_piece.go_down();
        down_cnt++;
        if(down_cnt >= 4){
            return false;
        }
    }

    //绘制方块
    block_set new_block_set = game_piece.report_block_pos();
    for (int i = 0; i < 4; i++){
        game_board.draw_block(cal_game_board_pos_x(new_block_set.block_pos[i][0]), cal_game_board_pos_y(new_block_set.block_pos[i][1]), game_piece.color);
    }

    return true;
}

//计算在board中x坐标等价为console中的x坐标
int Game::cal_game_board_pos_x(int x){
    return start_x + game_position.xlen + x * 2;
}

//计算在board中y坐标等价为console中的y坐标
int Game::cal_game_board_pos_y(int y){
    return start_y + game_position.ylen + y;
}

//将piece同步至board
void Game::update_board_from_piece(Board &gm_board){
    block_set tmp_block_set = game_piece.report_block_pos();
    for (int i = 0; i < 4; i++){
        gm_board.update_info(tmp_block_set.block_pos[i][0], tmp_block_set.block_pos[i][1], game_piece.color);
    }
    write_block_in_logs(tmp_block_set, get_filepath("DebugLogs"));
    return;
}

//对board进行判断与消除
void Game::eliminate_board_block(){
    int cnt = 0;
    for (int row = 0; row < 20; row++){
        if (game_board.whole_row_have_block(row)){
            for (int i = row; i > 0; i--){
                game_board.update_board_by_row(i - 1, i);
            }
            cnt++;
        }
    }
    if (cnt != 0) {
        m_score += 25 * cnt * (cnt + 3);
        redraw_the_board();
        update_score();
    }
    return;
}

//重新绘制board
void Game::redraw_the_board(){
    for (int j = 19; j >= 0; j--){
        for (int i = 0; i < 10; i++){
            game_board.clear_block(cal_game_board_pos_x(i), cal_game_board_pos_y(j));
        }
        draw_piece_block_set(game_piece.report_block_pos(), game_piece.color);
        Sleep(frame_time);
        for (int i = 0; i < 10; i++){
            game_board.draw_block(cal_game_board_pos_x(i), cal_game_board_pos_y(j), game_board.report_block_color(i, j));
        }
    }
    return;
}

//更新score显示
void Game::update_score(){
    if (m_score == 0)
        return;
    int digit = (m_score != 0) ? (int)log10(m_score) + 1 : 1;
    paint_info(start_x + score_pos[0] - digit, start_y + score_pos[1], m_score, WHITE);
    return;
}

//更新NEXT_BLOCK显示
void Game::update_next_block(int block_type){

    paint_info(start_x + 36, start_y + 7, "        ", BLACK);
    paint_info(start_x + 36, start_y + 8, "        ", BLACK);
    paint_info(start_x + 36, start_y + 9, "        ", BLACK);
    paint_info(start_x + 36, start_y + 10, "        ", BLACK);

    if (block_type == 0){
        game_board.draw_block(start_x + 38, start_y + 7, DARK_GREEN);
        game_board.draw_block(start_x + 38, start_y + 8, DARK_GREEN);
        game_board.draw_block(start_x + 38, start_y + 9, DARK_GREEN);
        game_board.draw_block(start_x + 38, start_y + 10, DARK_GREEN);
    }

    if (block_type == 1){
        game_board.draw_block(start_x + 38, start_y + 8, DARK_BLUE);
        game_board.draw_block(start_x + 38, start_y + 9, DARK_BLUE);
        game_board.draw_block(start_x + 36, start_y + 9, DARK_BLUE);
        game_board.draw_block(start_x + 40, start_y + 9, DARK_BLUE);
    }

    if (block_type == 2){
        game_board.draw_block(start_x + 37, start_y + 8, DARK_YELLOW);
        game_board.draw_block(start_x + 39, start_y + 8, DARK_YELLOW);
        game_board.draw_block(start_x + 37, start_y + 9, DARK_YELLOW);
        game_board.draw_block(start_x + 39, start_y + 9, DARK_YELLOW);
    }

    if (block_type == 3){
        game_board.draw_block(start_x + 38, start_y + 8, DARK_CYAN);
        game_board.draw_block(start_x + 40, start_y + 8, DARK_CYAN);
        game_board.draw_block(start_x + 38, start_y + 9, DARK_CYAN);
        game_board.draw_block(start_x + 36, start_y + 9, DARK_CYAN);
    }

    if (block_type == 4){
        game_board.draw_block(start_x + 38, start_y + 8, DARK_GRAY);
        game_board.draw_block(start_x + 36, start_y + 8, DARK_GRAY);
        game_board.draw_block(start_x + 38, start_y + 9, DARK_GRAY);
        game_board.draw_block(start_x + 40, start_y + 9, DARK_GRAY);
    }

    if (block_type == 5){
        game_board.draw_block(start_x + 36, start_y + 8, DARK_MAGENTA);
        game_board.draw_block(start_x + 36, start_y + 9, DARK_MAGENTA);
        game_board.draw_block(start_x + 38, start_y + 9, DARK_MAGENTA);
        game_board.draw_block(start_x + 40, start_y + 9, DARK_MAGENTA);
    }

    if (block_type == 6){
        game_board.draw_block(start_x + 40, start_y + 8, DARK_RED);
        game_board.draw_block(start_x + 36, start_y + 9, DARK_RED);
        game_board.draw_block(start_x + 38, start_y + 9, DARK_RED);
        game_board.draw_block(start_x + 40, start_y + 9, DARK_RED);
    }

    return;
}

//输出暂停标识
void Game::pause_symbol(){
    paint_info(start_x + 34, start_y + 22, "PAUSED", WHITE);
    paint_info(start_x + 34, start_y + 23, "P: Continue", WHITE);
    paint_info(start_x + 34, start_y + 24, "ESC: Exit", WHITE);
}

//删除暂停标识
void Game::pause_symbol_clear(){
    paint_info(start_x + 34, start_y + 22, "      ", BLACK);
    paint_info(start_x + 34, start_y + 23, "           ", BLACK);
    paint_info(start_x + 34, start_y + 24, "         ", BLACK);
}

//显示结束标识
void Game::game_end(int x, int y){

    show_cursor(false); 
    
    std::ifstream file(get_filepath("End"));

    std::string line;
    int row = y;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        paint_info(x, row, line, WHITE);
        row++;
        
        if (row > 50) break;
    }

    file.close();
}