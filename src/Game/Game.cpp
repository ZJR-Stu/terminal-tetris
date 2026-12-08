#include "game/Game.h"

#include "game/GameLoop.h"
#include "game/GameMenu.h"
#include "utils/FileUtils.h"
#include "utils/ConsoleUtils.h"

#include <windows.h>
#include <Shellapi.h>

const int skipInfoDeley = 0;
const int skipSleepDelay = 5;

//游戏主函数
void game_start(){
    Game new_game;
    Button::mid_x = 0;

    clear();

    //输出游戏开场介绍
    output_start_info(new_game.console_size.xlen / 2);
    clear(20);

    //监测console大小以使得用户调整
    bool flag = true;
    while (flag){
        new_game.init();
        flag = adjust_terminal_size(new_game.console_size, new_game.game_board_size);
    }
    note_not_to_adjust_console(new_game.console_size.xlen / 2);

    //初始化菜单和面板
    menu_init(new_game.start_x, new_game.start_y, new_game.console_size.xlen / 2);
    Button level(6, "Level setting", DARK_GRAY);
    Button help(11, "Help", WHITE);
    Button start_game(16, "Start the Game", WHITE);
    Button exit(21, "Exit", WHITE);
    level.draw_on_menu();
    help.draw_on_menu();
    start_game.draw_on_menu();
    exit.draw_on_menu();

    //执行菜单主循环
    position pos;
    enable_mouse_input();
    while (true){
        pos = get_mouse_position();

        if (help.button_pressed(pos)) {
            write_in_logs("Get the signal of HELP", get_filepath("DebugLogs"));
            HINSTANCE ret = ShellExecuteA(NULL, "open", GetAbsolutePathFromExe(get_filepath("Help")).c_str(), NULL, ".", SW_SHOW);
            write_pos_in_logs((long long)ret, 0, get_filepath("DebugLogs"));
        }

        if (start_game.button_pressed(pos)) {
            clear(20);

            new_game.game_loop();
            new_game.init();
            new_game.game_board.init_board();

            menu_init(new_game.start_x, new_game.start_y, new_game.console_size.xlen / 2);
            level.draw_on_menu();
            help.draw_on_menu();
            start_game.draw_on_menu();
            exit.draw_on_menu();
        }

        if (exit.button_pressed(pos)) {
            break;
        }
    }

    FreeConsole();

    return;
}

//输出起始信息
void output_start_info(int mid_pos) {
    const int infoDelay[] = {5, 30, 30, 100, 30, 10, 30, 50};
    const int sleepDelay[] = {200, 200, 200, 500, 200, 100};
    int infoIndex = -1, sleepIndex = -1;
    bool skip = false;
    auto getInfoDelay = [infoDelay, &skip, &infoIndex]()
                        { infoIndex++; return skip ? skipInfoDeley : infoDelay[infoIndex]; };
    auto getSleepDelay = [sleepDelay, &skip, &sleepIndex]()
                         { sleepIndex++; return skip ? skipSleepDelay : sleepDelay[sleepIndex]; };

    output_info(mid_pos, 1, "=========================================", getInfoDelay(), LIGHT_GRAY, skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 3, "Hello!", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 5, "Welcome to", getInfoDelay(), skip);
    output_info(mid_pos, 7, "TINY TETRIS Version 1.1", getInfoDelay(), CYAN, skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 9, "Try to achieve the highest score! :D", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 11, "=========================================", getInfoDelay(), LIGHT_GRAY, skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 14, "Ready?", getInfoDelay(), RED, skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 16, "Press any key to begin your game...", getInfoDelay(), skip);

    write_in_debug_logs(skip ? "Need to Skip" : "Can't Skip");

    clear_buffer();
    wait_until_kbhit();
}

//监测console大小以使得用户调整
bool adjust_terminal_size(canvas_size console, canvas_size game_board){
    if((console.xlen < game_board.xlen) || (console.ylen < game_board.ylen)){
        output_info(console.xlen / 2, 2, "Please enlarge your terminal window before playing", 50);
        output_info(console.xlen / 2, 4, "to ensure the game displays correctly :D", 50);
        Sleep(100);
        output_info(console.xlen / 2, 6, "Press any key to continue when you're ready.", 50);
        wait_until_kbhit();
        clear(20);
        return true;
    }
    return false;
}

void note_not_to_adjust_console(int mid_pos){
    const int infoDelay[] = {20, 20, 20, 20, 20, 50};
    const int sleepDelay[] = {100, 40, 500, 50, 500};
    int infoIndex = -1, sleepIndex = -1;
    bool skip = false;
    auto getInfoDelay = [infoDelay, &skip, &infoIndex]()
                        { infoIndex++; return skip ? skipInfoDeley : infoDelay[infoIndex]; };
    auto getSleepDelay = [sleepDelay, &skip, &sleepIndex]()
                         { sleepIndex++; return skip ? skipSleepDelay : sleepDelay[sleepIndex]; };

    output_info(mid_pos, 5, "TINY TETRIS v1.1 does not yet support terminal resizing", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 7, "To ensure the game runs properly", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 9, "Please keep the current window size and do not resize", getInfoDelay(), RED, skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 11, "If the game glitches after resizing", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 13, "Simply restart the program to fix it", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    output_info(mid_pos, 15, "Press any key to start the game...", getInfoDelay(), skip);

    clear_buffer();
    wait_until_kbhit();
}

// 以 color 颜色（默认为白色）输出居中信息，如果接收到键盘被按下，则将 skip 标志位置为 true
void output_info(int mid_pos, int row, std::string info, int output_delay_time){
    int len = (int)info.length();
    paint_info(mid_pos - len / 2, row, info, WHITE, output_delay_time);
}
void output_info(int mid_pos, int row, std::string info, int output_delay_time, bool& skip){
    int len = (int)info.length();
    paint_info(mid_pos - len / 2, row, info, WHITE, output_delay_time);
    skip = keyboardHit() | skip;
}
void output_info(int mid_pos, int row, std::string info, int output_delay_time, int color){
    int len = (int)info.length();
    paint_info(mid_pos - len / 2, row, info, color, output_delay_time);
}
void output_info(int mid_pos, int row, std::string info, int output_delay_time, int color, bool& skip){
    int len = (int)info.length();
    paint_info(mid_pos - len / 2, row, info, color, output_delay_time);
    skip = keyboardHit() | skip;
}

// 菜单初始化，从 (x, y) 开始打印菜单，中心为 mid
void menu_init(int x, int y, int mid){
    Button::mid_x = mid;    // 初始化中心区域
    draw_menu(x, y, 25);        // 绘制菜单面板主体
    output_info(mid, 25, "Note: Gray buttons are currently unavailable.", 0);
}