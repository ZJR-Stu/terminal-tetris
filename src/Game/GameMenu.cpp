#include "game/GameMenu.h"

#include <fstream>
#include <vector>
#include <windows.h>

#include "utils/FileUtils.h"

int Button::mid_x;

Button::Button(int pos_row, std::string button_name, int bt_color){
    name = button_name;
    row = pos_row;
    color = bt_color;
    width = default_button_width;
}

void Button::draw_on_menu(){
    //打印边框
    for (int x = -width / 2 + 1; x <= width / 2 - 1; x++){
        paintInfo(mid_x + x, row - 1, "─", color);
        paintInfo(mid_x + x, row + 1, "─", color);
    }
    paintInfo(mid_x - width / 2, row - 1, "╭", color);
    paintInfo(mid_x - width / 2, row, "│", color);
    paintInfo(mid_x - width / 2, row + 1, "╰", color);
    paintInfo(mid_x + width / 2, row - 1, "╮", color);
    paintInfo(mid_x + width / 2, row, "│", color);
    paintInfo(mid_x + width / 2, row + 1, "╯", color);

    //打印按钮文字
    paintInfo(mid_x - name.length() / 2, row, name, color);

    return;
}

//判断按钮是否被按下
bool Button::button_pressed(Position pos){
    if (pos.x >= mid_x - width / 2 && pos.x <= mid_x + width / 2){
        if (pos.y >= row - 1 && pos.y <= row + 1){
            return true;
        }
    }
    return false;
}

// 从(x,y)处开始绘制游戏面板
void draw_menu(int x, int y, int delayTime) {
    clear(20);

    showCursor(false); 
    
    std::ifstream file(getFilepath("MenuInfo"));

    std::vector<std::string> menu;
    std::string line;
    int row;

    while (std::getline(file, line)) {
        menu.push_back(line);
        if (row > 50) break;
    }
    for (row = 0; row <= (int)(menu.size() - 1) - row; row++) {
        paintInfo(x, y + row, menu.at(row), WHITE);
        if (row != (int)(menu.size() - 1) - row) 
            paintInfo(x, y + (int)(menu.size() - 1) - row, menu.at((int)(menu.size() - 1) - row), WHITE);
        Sleep(delayTime);
    }

    file.close();
}
