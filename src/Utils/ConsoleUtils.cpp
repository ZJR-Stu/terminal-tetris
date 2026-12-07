#include "utils/ConsoleUtils.h"
#include <windows.h>
#include <iostream>
#include <conio.h>

// 是否展示光标
void show_cursor(bool show){
    CONSOLE_CURSOR_INFO cursor_info;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor_info);
    cursor_info.bVisible = show;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor_info);
}

// 将光标移动至 (x, y) 处
void cursor_move(int x,int y){
    COORD tmp;
    tmp.X = x, tmp.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), tmp);
}

// 在 (x, y) 处以 color 颜色写入字符串 info
void paint_info(int x, int y, std::string info, int color){
    cursor_move(x, y);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    std::cout << info;
}

// 在 (x, y) 处以 color 颜色写入数字 info
void paint_info(int x, int y, int info, int color){
    cursor_move(x, y);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    std::cout << info;
}

//在 (x, y) 处以 color 颜色以 delay_time 的延迟写入字符串 info
void paint_info(int x, int y, std::string info, int color, int delay_time){
    cursor_move(x, y);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    int info_length = info.length();
    for (int i = 0; i < info_length; i++){
        std::cout << info[i];
        Sleep(delay_time);
    }
}

// 得到当前窗口大小
canvas_size get_console_size(){
    canvas_size console_size;

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);

    console_size.xlen = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    console_size.ylen = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    return console_size;
}

//开启鼠标输入
void enable_mouse_input(){
    DWORD mode;
    GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode);
    mode &= ~ENABLE_QUICK_EDIT_MODE;
    SetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), mode | ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS);
}

//关闭鼠标输入
void forbid_mouse_input(){
    DWORD mode;
    GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode);
    SetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), mode & ~ENABLE_MOUSE_INPUT);
}

// 等待直到用户点下鼠标左键，返回坐标值
position get_mouse_position(){
    INPUT_RECORD ir_event;
    DWORD event_num;
    position tmp_pos;
    while(true) {
        ReadConsoleInput(GetStdHandle(STD_INPUT_HANDLE), &ir_event, 1, &event_num);

        if (ir_event.EventType == MOUSE_EVENT){
            _MOUSE_EVENT_RECORD mer = ir_event.Event.MouseEvent;
            if (mer.dwButtonState == FROM_LEFT_1ST_BUTTON_PRESSED){
                tmp_pos.x = mer.dwMousePosition.X;
                tmp_pos.y = mer.dwMousePosition.Y;
                return tmp_pos;
            }
        }
    }
}

void clear(int delayTime){
    show_cursor(false);
    std::string line;
    for (int i = 0; i < get_console_size().xlen; i++)
        line += " ";
    for (int y = 0; y <= get_console_size().ylen - y - 1; y++) {
        paint_info(0, y, line, BLACK);
        paint_info(0, get_console_size().ylen - y - 1, line, BLACK);
        Sleep(delayTime);
    }
    return;
}

//等待直到用户给予键盘反馈
void wait_until_kbhit(){
    _getch();
}

// 清空键盘缓冲区
void clear_buffer() {
    while (_kbhit())
        _getch();
}

// 检查缓冲区内是否有未读取字符
bool keyboardHit() {
    if (_kbhit()) {
        clear_buffer();
        return true;
    }
    return false;
}