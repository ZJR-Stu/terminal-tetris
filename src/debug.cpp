#include "Game/Game.h"
#include "utils/FileUtils.h"
#include "utils/ini-tools/ini-tools.h"
#include <windows.h>

int main(){
    clearLogs(getFilepath("DebugLogs"));

    SetConsoleOutputCP(CP_UTF8);

    IniFile inif(getFilepath("KeyboardConfig"));

    // system("pause");
    return 0;
}