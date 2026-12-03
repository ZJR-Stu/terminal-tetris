#include "utils/ini-tools/ini-tools.h"

#include <string>
#include <vector>
#include <fstream>
#include <iostream>

#include "utils/FileUtils.h"

std::string IniFile::Section::getStr() {
    std::string ret;
    ret += "[" + sectionName + "]\n";
    for (auto kv : config) 
        ret += kv.getStr() + "\n";
    return ret + "\n";
}

std::string IniFile::getStr() {
    std::string ret;
    for (auto kv : globalConfig) 
        ret += kv.getStr() + "\n";
    for (auto section : mainConfig)
        ret += section.getStr();
    return ret;
}

IniFile::~IniFile() {
    flash();
}

void IniFile::iniInitialize(std::string filePath) {
    this->filePath = filePath;
    std::ifstream in_file(filePath, std::ios::in);
    if (!in_file.is_open()) {
        write_in_debug_logs("Can't open file at " + filePath + ", please check if it's correct!");
        return;
    }

    std::string str;
    size_t it;
    Section sec;
    bool inSection = false;
    while (std::getline(in_file, str)) {
        it = str.find('[');
        if (it != str.npos) {
            if (inSection)
                mainConfig.push_back(sec);
            sec.clear();
            sec.sectionName = str.substr(it + 1, str.find(']') - it - 1);
            inSection = true;
            continue;
        }
        it = str.find('=');
        if (it != str.npos) {
            if (inSection) {
                sec.config.push_back(KV(str.substr(0, it - 1), str.substr(it + 2, str.find(' ', it + 2) - it - 2)));
            } else {
                globalConfig.push_back(KV(str.substr(0, it - 1), str.substr(it + 2, str.find(' ', it + 2) - it - 2)));
            }
        }
    }
    mainConfig.push_back(sec);
}

void IniFile::flash() {
    std::ofstream out_file(filePath, std::ios::out);
    if (!out_file.is_open()) 
        return;

    out_file << getStr();
}

// if can't find key, return "can't find key"
std::string IniFile::searchGlobalValue(std::string key) const {
    for (auto globalKV : globalConfig) {
        if (globalKV.key == key)
            return globalKV.value;
    }
    return "can't find key";
}

// if can't find section, return "can't find section". if can't find key, return "can't find key"
std::string IniFile::searchSectionValue(std::string sectionName, std::string key) const {
    for (auto section : mainConfig) {
        if (section.sectionName == sectionName) {
            for (auto kv : section.config) 
                if (kv.key == key)
                    return kv.value;
            return "can't find key";
        }
    }
    return "can't find section";
}