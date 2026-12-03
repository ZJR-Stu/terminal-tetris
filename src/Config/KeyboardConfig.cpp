#include "config/KeyboardConfig.h"
#include "utils/ini-tools/ini-tools.h"
#include "Utils/FileUtils.h"

//"CannotFind" & "CannotRead" for error return value 
std::string read_keyboardconfig_str(std::string targetSection, std::string targetKey){
    IniFile KeyboardConfigINI(get_filepath("KeyboardConfig"));
    
    if(KeyboardConfigINI.ParseError()){
        write_in_logs("Cannot read file " + get_filepath("KeyboardConfig"), get_filepath("DebugLogs"));
        return "CannotRead";
    }

    std::string tmpValue = KeyboardConfigINI.searchSectionValue(targetSection, targetKey);

    if(tmpValue == "can't find key" || tmpValue == "can't find section"){
        write_in_logs("Cannot find target Value " + get_filepath("KeyboardConfig"), get_filepath("DebugLogs"));
        return "CannotFind";
    }

    return tmpValue;
}

void clear_keyboardconfig(){
    clear_logs(get_filepath("KeyboardConfig"));
}

void write_keyboardconfig(KeyboardConfig targetConfig){
    IniFile KeyboardConfigINI(get_filepath("KeyboardConfig"));

    if(KeyboardConfigINI.ParseError()){
        write_in_logs("Cannot write in file " + get_filepath("KeyboardConfig"), get_filepath("DebugLogs"));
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