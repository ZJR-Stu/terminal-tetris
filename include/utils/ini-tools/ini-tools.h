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
    };

    std::vector<KV> globalConfig;
    std::vector<Section> mainConfig;
    std::string filePath;

    std::string getStr();

public:
    IniFile() = default;
    ~IniFile();

    IniFile(std::string filePath) { iniInitialize(filePath); }      // 根据读入文件初始化
    void iniInitialize(std::string filePath);                       // 根据读入文件初始化
    void flash();                                                   // 根据目前状态更新文件数据

    // for checking data
    std::string searchGlobalValue(std::string key) const;
    std::string searchSectionValue(std::string sectionName, std::string key) const;
};