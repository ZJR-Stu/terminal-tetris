#include "utils/FileUtils.h"
#include <string>
#include <iostream>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

std::string getFilepath(std::string index){
    if(index == "UsersData")
        return "data/users/UsersData.ini";
    if(index == "KeyboardConfig")
        return "data/config/KeyboardConfig.ini";
    if(index == "DebugLogs")
        return "logs/debug.txt";
    if(index == "BoardInfo")
        return "data/config/BoardInfo.txt";
    if(index == "MenuInfo")
        return "data/config/MenuInfo.txt";
    if(index == "Help")
        return "data/help.txt";
    if(index == "End")
        return "data/config/EndInfo.txt";

    writeInLogs("Error: Find Nothing when running getFilepath(" + index + ") function.", "logs/debug.txt");

    return "FindNothing";
}

void writeInLogs(std::string information, std::string file_path){
    std::ofstream file(file_path, std::ios::app);
    if (file.is_open()) {
        file << getSystemTime() << information << std::endl;
    }
    return;
}

void writeInDebugLogs(std::string information){
    std::ofstream file(getFilepath("DebugLogs"), std::ios::app);
    if (file.is_open()) {
        file << getSystemTime() << information << std::endl;
    }
    return;
}

void writePosInLogs(int x, int y, std::string file_path){
    std::ofstream file(file_path, std::ios::app);
    if (file.is_open()) {
        file << getSystemTime() << "(" << x << ", " << y << ")" << std::endl;
    }
    return;
}

void writeBlockInLogs(blockSet tmp_blockSet, std::string file_path) {
    writeInLogs("The four block position:", getFilepath("DebugLogs"));
    for (int i = 0; i < 4; i++){
        writePosInLogs(tmp_blockSet.block_pos[i][0], tmp_blockSet.block_pos[i][1], getFilepath("DebugLogs"));
    }
}

void clearLogs(std::string file_path) {
    std::ofstream file(file_path, std::ios::out);
}

std::string getSystemTime(){
    auto t = std::time(nullptr);
    auto localTime = std::localtime(&t);

    char system_time[100];
    std::strftime(system_time, sizeof(system_time), "[%Y-%m-%d %H:%M:%S]  ", localTime);

    return std::string(system_time);
}

int randMod(int mod){
    srand(time(0));
    return rand() % mod;
}

std::string GetAbsolutePathFromExe(const std::string& relativePath) {
    char buffer[MAX_PATH];
    GetModuleFileNameA(NULL, buffer, MAX_PATH);

    std::string exePath(buffer);

    size_t pos = exePath.find_last_of("\\/");
    std::string exeDir = exePath.substr(0, pos + 1);

    return exeDir + relativePath;
}