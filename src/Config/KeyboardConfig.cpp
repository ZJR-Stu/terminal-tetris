#include "config/KeyboardConfig.h"
#include "utils/ini-tools/ini-tools.h"
#include "Utils/FileUtils.h"

//"CannotFind" & "CannotRead" for error return value 
std::string read_keyboardconfig_str(std::string targetSection, std::string targetKey){
    IniFile KeyboardConfigINI(getFilepath("KeyboardConfig"));
    
    if(KeyboardConfigINI.ParseError()){
        writeInLogs("Cannot read file " + getFilepath("KeyboardConfig"), getFilepath("DebugLogs"));
        return "CannotRead";
    }

    std::string tmpValue = KeyboardConfigINI.searchSectionValue(targetSection, targetKey);

    if(tmpValue == "can't find key" || tmpValue == "can't find section"){
        writeInLogs("Cannot find target Value " + getFilepath("KeyboardConfig"), getFilepath("DebugLogs"));
        return "CannotFind";
    }

    return tmpValue;
}

void clear_keyboardconfig(){
    clearLogs(getFilepath("KeyboardConfig"));
}

void write_keyboardconfig(KeyboardConfig targetConfig){
    IniFile KeyboardConfigINI(getFilepath("KeyboardConfig"));

    if(KeyboardConfigINI.ParseError()){
        writeInLogs("Cannot write in file " + getFilepath("KeyboardConfig"), getFilepath("DebugLogs"));
        return;
    }

    KeyboardConfigINI.addSection(targetConfig.section);
    KeyboardConfigINI.addSectionValue(targetConfig.section, "Rotate", targetConfig.rotate);
    KeyboardConfigINI.addSectionValue(targetConfig.section, "Left", targetConfig.left);
    KeyboardConfigINI.addSectionValue(targetConfig.section, "Right", targetConfig.right);
    KeyboardConfigINI.addSectionValue(targetConfig.section, "Down", targetConfig.rotate);
    KeyboardConfigINI.addSectionValue(targetConfig.section, "FastDown", targetConfig.fastdown);
    KeyboardConfigINI.addSectionValue(targetConfig.section, "Pause", targetConfig.pause);
}