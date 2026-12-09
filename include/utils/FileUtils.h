#pragma once
#include <string>

struct blockSet {
    int block_pos[4][2];
};

std::string getFilepath(std::string index);
void writeInLogs(std::string information, std::string file_path);
void writeInDebugLogs(std::string information);
void clearLogs(std::string file_path);
std::string getSystemTime();

void writePosInLogs(int x, int y, std::string file_path);
void writeBlockInLogs(blockSet tmp_blockSet, std::string file_path);

int randMod(int mod);

std::string GetAbsolutePathFromExe(const std::string &relativePath);