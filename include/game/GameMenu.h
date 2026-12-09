#pragma once

#include <string>
#include "utils/ConsoleUtils.h"

const int default_button_width = 26;

class Button
{
private:
    std::string name;
    int row, width, color;

public:
    static int mid_x;

    Button(int row, std::string name, int bt_color);
    void draw_on_menu();
    bool button_pressed(Position pos);
};

void draw_menu(int x, int y, int delayTime = 0);