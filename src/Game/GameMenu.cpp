#include "game/GameMenu.h"

#include <fstream>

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
        paint_info(mid_x + x, row - 1, "─", color);
        paint_info(mid_x + x, row + 1, "─", color);
    }
    paint_info(mid_x - width / 2, row - 1, "╭", color);
    paint_info(mid_x - width / 2, row, "│", color);
    paint_info(mid_x - width / 2, row + 1, "╰", color);
    paint_info(mid_x + width / 2, row - 1, "╮", color);
    paint_info(mid_x + width / 2, row, "│", color);
    paint_info(mid_x + width / 2, row + 1, "╯", color);

    //打印按钮文字
    paint_info(mid_x - name.length() / 2, row, name, color);

    return;
}

//判断按钮是否被按下
bool Button::button_pressed(position pos){
    if (pos.x >= mid_x - width / 2 && pos.x <= mid_x + width / 2){
        if (pos.y >= row - 1 && pos.y <= row + 1){
            return true;
        }
    }
    return false;
}

//从(x,y)处开始绘制游戏面板
void draw_menu(int x, int y) {
    clear();

    show_cursor(false); 
    
    std::ifstream file(get_filepath("MenuInfo"));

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
