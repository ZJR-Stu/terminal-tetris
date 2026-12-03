#include "utils/FileUtils.h"
#include <string>
#include <iostream>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

std::string get_filepath(std::string index){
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

    write_in_logs("Error: Find Nothing when running get_filepath(" + index + ") function.", "logs/debug.txt");

    return "FindNothing";
}

void write_in_logs(std::string information, std::string file_path){
    std::ofstream file(file_path, std::ios::app);
    if (file.is_open()) {
        file << get_system_time() << information << std::endl;
    }
    return;
}

void write_in_debug_logs(std::string information){
    std::ofstream file(get_filepath("DebugLogs"), std::ios::app);
    if (file.is_open()) {
        file << get_system_time() << information << std::endl;
    }
    return;
}

void write_pos_in_logs(int x, int y, std::string file_path){
    std::ofstream file(file_path, std::ios::app);
    if (file.is_open()) {
        file << get_system_time() << "(" << x << ", " << y << ")" << std::endl;
    }
    return;
}

void write_block_in_logs(block_set tmp_block_set, std::string file_path) {
    write_in_logs("The four block position:", get_filepath("DebugLogs"));
    for (int i = 0; i < 4; i++){
        write_pos_in_logs(tmp_block_set.block_pos[i][0], tmp_block_set.block_pos[i][1], get_filepath("DebugLogs"));
    }
}

void clear_logs(std::string file_path) {
    std::ofstream file(file_path, std::ios::out);
}

std::string get_system_time(){
    auto t = std::time(nullptr);
    auto localTime = std::localtime(&t);

    char system_time[100];
    std::strftime(system_time, sizeof(system_time), "[%Y-%m-%d %H:%M:%S]  ", localTime);

    return std::string(system_time);
}

int rand_mod(int mod){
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