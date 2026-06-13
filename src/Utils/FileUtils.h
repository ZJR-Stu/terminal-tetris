#pragma once
#include <string>
#include <iostream>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

struct block_set{
    int block_pos[4][2];
};

std::string get_filepath(std::string index);
void write_in_logs(std::string information, std::string file_path);
void clear_logs(std::string file_path);
std::string get_system_time();

void write_pos_in_logs(int x, int y, std::string file_path);
void write_block_in_logs(block_set tmp_block_set, std::string file_path);

int rand_mod(int mod);

std::string GetAbsolutePathFromExe(const std::string &relativePath);