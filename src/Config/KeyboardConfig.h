#pragma once
#include <string>
#include <fstream>
#include "../../include/cpp/INIReader.h"
#include "../Utils/FileUtils.h"

struct KeyboardConfig{
    std::string rotate, left, right, down, fastdown, pause, section;
};

std::string read_keyboardconfig_str(std::string targetSection, std::string targetKey);
void clear_keyboardconfig();
void write_keyboardconfig(KeyboardConfig targetConfig);