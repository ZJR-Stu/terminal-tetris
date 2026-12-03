#include "Game/Game.h"
#include "utils/FileUtils.h"
#include <windows.h>


int main(){
    clear_logs(get_filepath("DebugLogs"));

    SetConsoleOutputCP(CP_UTF8);
    game_start();

    return 0;
}