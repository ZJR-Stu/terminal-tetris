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
    this->m_filePath = filePath;
    std::ifstream in_file(filePath, std::ios::in);
    if (!in_file.is_open()) {
        write_in_debug_logs("Can't open file at " + filePath + ", please check if it's correct!");
        parseError = true;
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
    std::ofstream out_file(m_filePath, std::ios::out);
    if (!out_file.is_open()) 
        return;

    out_file << getStr();
}

std::vector<IniFile::KV>::iterator IniFile::getGlobalKeyIterator(std::string key, short &flag) {
    flag = 1; // can't find
    auto globalKV = globalConfig.begin();
    for (; globalKV != globalConfig.end(); ++globalKV) 
        if (globalKV->key == key) {
            flag = 0;
            break;
        }
    return globalKV;
}

std::vector<IniFile::KV>::iterator IniFile::getSectionKeyIterator(std::string sectionName, std::string key, short &flag) {
    flag = 1; // can't find key
    short sectionFlag;
    auto section = getSectionIterator(sectionName, sectionFlag);
    if (sectionFlag == 1) {
        flag = 2; // can't find section
        return globalConfig.end();
    }
    auto sectionKV = section->config.begin();
    for (; sectionKV != section->config.end(); ++sectionKV) 
        if (sectionKV->key == key) {
            flag = 0;
            break;
        }
    return sectionKV;
}

std::vector<IniFile::Section>::iterator IniFile::getSectionIterator(std::string sectionName, short &flag) {
    flag = 1; // can't find
    auto section = mainConfig.begin();
    for (; section != mainConfig.end(); ++section) 
        if (section->sectionName == sectionName) {
            flag = 0;
            break;
        }
    return section;
}

std::string IniFile::searchGlobalValue(std::string key) {
    short flag;
    auto it = getGlobalKeyIterator(key, flag);
    if (flag == 1) 
        return "can't find";
    else
        return it->value;
}

std::string IniFile::searchSectionValue(std::string sectionName, std::string key) {
    short flag;
    auto it = getSectionKeyIterator(sectionName, key, flag);
    if (flag == 0) {
        return it->value;
    } else if (flag == 1) {
        return "can't find key";
    } else {
        return "can't find section";
    }
}

void IniFile::setGlobalValue(std::string key, std::string value) {
    short flag;
    auto it = getGlobalKeyIterator(key, flag);
    if (flag == 0) {
        it->value = value;
    }
}

void IniFile::setSectionValue(std::string sectionName, std::string key, std::string value) {
    short flag;
    auto it = getSectionKeyIterator(sectionName, key, flag);
    if (flag == 0) {
        it->value = value;
    }
}

void IniFile::addGlobalValue(std::string key, std::string value) {
    short flag;
    getGlobalKeyIterator(key, flag);
    if (flag == 1) {
        globalConfig.push_back(KV(key, value));
    }
}

void IniFile::addSectionValue(std::string sectionName, std::string key, std::string value) {
    short flag;
    getSectionKeyIterator(sectionName, key, flag);
    if (flag == 1) {
        auto it = getSectionIterator(sectionName, flag);
        it->config.push_back(KV(key, value));
    }
}

void IniFile::addSection(std::string sectionName) {
    short flag;
    getSectionIterator(sectionName, flag);
    if (flag == 1) {
        mainConfig.push_back(Section(sectionName));
    }
}

void IniFile::deleteGlobalKey(std::string key) {
    short flag;
    auto it = getGlobalKeyIterator(key, flag);
    if (flag == 0) {
        globalConfig.erase(it);
    }
}

void IniFile::deleteSectionKey(std::string sectionName, std::string key) {
    short flag;
    auto sectionIt = getSectionIterator(sectionName, flag);
    auto it = getSectionKeyIterator(sectionName, key, flag);
    if (flag == 0) {
        sectionIt->config.erase(it);
    }
}

void IniFile::deleteSection(std::string sectionName) {
    short flag;
    auto it = getSectionIterator(sectionName, flag);
    if (flag == 0) {
        mainConfig.erase(it);
    }
}