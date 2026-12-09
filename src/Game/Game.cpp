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
void gameStart(){
    Game new_game;
    Button::mid_x = 0;

    clear();

    //输出游戏开场介绍
    outputStartnfo(new_game.getConsoleSize().xlen / 2);
    clear(20);

    //监测console大小以使得用户调整
    bool flag = true;
    while (flag){
        new_game.init();
        flag = adjustTerminalSize(new_game.getConsoleSize(), new_game.getGameBoardSize());
    }
    noteNotToAdjustConsoleSize(new_game.getConsoleSize().xlen / 2);

    //初始化菜单和面板
    menuInit(new_game.getStartX(), new_game.getStartY(), new_game.getConsoleSize().xlen / 2);
    Button level(6, "Level setting", DARK_GRAY);
    Button help(11, "Help", WHITE);
    Button start_game(16, "Start the Game", WHITE);
    Button exit(21, "Exit", WHITE);
    level.draw_on_menu();
    help.draw_on_menu();
    start_game.draw_on_menu();
    exit.draw_on_menu();

    //执行菜单主循环
    Position pos;
    enableMouseInput();
    while (true){
        pos = getMousePosition();

        if (help.button_pressed(pos)) {
            writeInLogs("Get the signal of HELP", getFilepath("DebugLogs"));
            HINSTANCE ret = ShellExecuteA(NULL, "open", GetAbsolutePathFromExe(getFilepath("Help")).c_str(), NULL, ".", SW_SHOW);
            writePosInLogs((long long)ret, 0, getFilepath("DebugLogs"));
        }

        if (start_game.button_pressed(pos)) {
            clear(20);

            new_game.game_loop();
            new_game.init();

            menuInit(new_game.getStartX(), new_game.getStartY(), new_game.getConsoleSize().xlen / 2);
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
void outputStartnfo(int mid_pos) {
    const int infoDelay[] = {5, 30, 30, 100, 30, 10, 30, 50};
    const int sleepDelay[] = {200, 200, 200, 500, 200, 100};
    int infoIndex = -1, sleepIndex = -1;
    bool skip = false;
    auto getInfoDelay = [infoDelay, &skip, &infoIndex]()
                        { infoIndex++; return skip ? skipInfoDeley : infoDelay[infoIndex]; };
    auto getSleepDelay = [sleepDelay, &skip, &sleepIndex]()
                         { sleepIndex++; return skip ? skipSleepDelay : sleepDelay[sleepIndex]; };

    outputInfo(mid_pos, 1, "=========================================", getInfoDelay(), LIGHT_GRAY, skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 3, "Hello!", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 5, "Welcome to", getInfoDelay(), skip);
    outputInfo(mid_pos, 7, "TINY TETRIS Version 1.1", getInfoDelay(), CYAN, skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 9, "Try to achieve the highest score! :D", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 11, "=========================================", getInfoDelay(), LIGHT_GRAY, skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 14, "Ready?", getInfoDelay(), RED, skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 16, "Press any key to begin your game...", getInfoDelay(), skip);

    writeInDebugLogs(skip ? "Need to Skip" : "Can't Skip");

    clearBuffer();
    waitUntilKbhit();
}

//监测console大小以使得用户调整
bool adjustTerminalSize(CanvasSize console, CanvasSize gameBoard){
    if((console.xlen < gameBoard.xlen) || (console.ylen < gameBoard.ylen)){
        outputInfo(console.xlen / 2, 2, "Please enlarge your terminal window before playing", 50);
        outputInfo(console.xlen / 2, 4, "to ensure the game displays correctly :D", 50);
        Sleep(100);
        outputInfo(console.xlen / 2, 6, "Press any key to continue when you're ready.", 50);
        waitUntilKbhit();
        clear(20);
        return true;
    }
    return false;
}

void noteNotToAdjustConsoleSize(int mid_pos){
    const int infoDelay[] = {20, 20, 20, 20, 20, 50};
    const int sleepDelay[] = {100, 40, 500, 50, 500};
    int infoIndex = -1, sleepIndex = -1;
    bool skip = false;
    auto getInfoDelay = [infoDelay, &skip, &infoIndex]()
                        { infoIndex++; return skip ? skipInfoDeley : infoDelay[infoIndex]; };
    auto getSleepDelay = [sleepDelay, &skip, &sleepIndex]()
                         { sleepIndex++; return skip ? skipSleepDelay : sleepDelay[sleepIndex]; };

    outputInfo(mid_pos, 5, "TINY TETRIS v1.1 does not yet support terminal resizing", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 7, "To ensure the game runs properly", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 9, "Please keep the current window size and do not resize", getInfoDelay(), RED, skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 11, "If the game glitches after resizing", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 13, "Simply restart the program to fix it", getInfoDelay(), skip);
    Sleep(getSleepDelay());
    outputInfo(mid_pos, 15, "Press any key to start the game...", getInfoDelay(), skip);

    clearBuffer();
    waitUntilKbhit();
}

// 以 color 颜色（默认为白色）输出居中信息，如果接收到键盘被按下，则将 skip 标志位置为 true
void outputInfo(int mid_pos, int row, std::string info, int output_delay_time){
    int len = (int)info.length();
    paintInfo(mid_pos - len / 2, row, info, WHITE, output_delay_time);
}
void outputInfo(int mid_pos, int row, std::string info, int output_delay_time, bool& skip){
    int len = (int)info.length();
    paintInfo(mid_pos - len / 2, row, info, WHITE, output_delay_time);
    skip = keyboardHit() | skip;
}
void outputInfo(int mid_pos, int row, std::string info, int output_delay_time, int color){
    int len = (int)info.length();
    paintInfo(mid_pos - len / 2, row, info, color, output_delay_time);
}
void outputInfo(int mid_pos, int row, std::string info, int output_delay_time, int color, bool& skip){
    int len = (int)info.length();
    paintInfo(mid_pos - len / 2, row, info, color, output_delay_time);
    skip = keyboardHit() | skip;
}

// 菜单初始化，从 (x, y) 开始打印菜单，中心为 mid
void menuInit(int x, int y, int mid){
    Button::mid_x = mid;    // 初始化中心区域
    draw_menu(x, y, 25);        // 绘制菜单面板主体
    outputInfo(mid, 25, "Note: Gray buttons are currently unavailable.", 0);
}