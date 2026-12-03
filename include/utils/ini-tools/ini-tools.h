// -------------------------------------------
// 内置 INI 格式文件阅读与修改器
// 仅支持 INI 部分功能，仅为本项目服务
// 不支持注释功能
// 写回为破坏性写回，会按照读入的统一格式进行输出
// -------------------------------------------

#pragma once

#include <string>
#include <vector>

class IniFile {
    struct KV {
        std::string key, value;
        KV(std::string key, std::string val) : key(key), value(val) {}
        std::string getStr() { 
            return key + " = " + value + " "; 
        }
    };
    struct Section {
        std::string sectionName;
        std::vector<KV> config;
        std::string getStr();
        void clear() {
            sectionName.clear();
            config.clear();
        }

        Section() {}
        Section(std::string sectionName) : sectionName(sectionName) {}
    };

    std::vector<KV> globalConfig;
    std::vector<Section> mainConfig;
    std::string m_filePath;

    bool parseError = false;

    std::string getStr();

    std::vector<KV>::iterator getGlobalKeyIterator(std::string key, short &flag);
    std::vector<KV>::iterator getSectionKeyIterator(std::string sectionName, std::string key, short &flag);
    std::vector<Section>::iterator getSectionIterator(std::string sectionName, short &flag);

public:
    IniFile() = default;
    ~IniFile();

    IniFile(std::string filePath) { iniInitialize(filePath); }      // 根据读入文件初始化
    void iniInitialize(std::string filePath);                       // 根据读入文件初始化
    void flash();                                                   // 根据目前状态更新文件数据
    bool ParseError() { return parseError; }

    // for checking data
    std::string searchGlobalValue(std::string key);
    std::string searchSectionValue(std::string sectionName, std::string key);

    // for editing data
    void setGlobalValue(std::string key, std::string value);
    void setSectionValue(std::string sectionName, std::string key, std::string value);
    void addGlobalValue(std::string key, std::string value);
    void addSectionValue(std::string sectionName, std::string key, std::string value);
    void addSection(std::string sectionName);
    void deleteGlobalKey(std::string key);
    void deleteSectionKey(std::string sectionName, std::string key);
    void deleteSection(std::string sectionName);
};