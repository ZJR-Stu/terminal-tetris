#include "Game/Game.h"
#include "utils/FileUtils.h"
#include "utils/ini-tools/ini-tools.h"
#include <windows.h>

int main(){
    clear_logs(get_filepath("DebugLogs"));

    SetConsoleOutputCP(CP_UTF8);

    IniFile inif(get_filepath("KeyboardConfig"));

    // system("pause");
    return 0;
}