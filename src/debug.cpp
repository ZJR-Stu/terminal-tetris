#include "Game/Game.h"
#include <windows.h>
#include <iostream>
#include <cstdio>

int main(){
    clear_logs(get_filepath("DebugLogs"));

    SetConsoleOutputCP(CP_UTF8);
    game_start();

    // system("pause");
    return 0;
}