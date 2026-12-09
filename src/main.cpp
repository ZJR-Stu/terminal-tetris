#include "Game/Game.h"
#include "utils/FileUtils.h"
#include <windows.h>


int main(){
    clearLogs(getFilepath("DebugLogs"));

    SetConsoleOutputCP(CP_UTF8);
    gameStart();

    return 0;
}