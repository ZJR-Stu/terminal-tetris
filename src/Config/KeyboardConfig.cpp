#include "config/KeyboardConfig.h"
#include <fstream>
#include "Utils/FileUtils.h"
// #include "../../include/cpp/INIReader.h"

//"CannotFind" & "CannotRead" for error return value 
std::string read_keyboardconfig_str(std::string targetSection, std::string targetKey){
    INIReader KeyboardConfigINI(get_filepath("KeyboardConfig"));
    
    if(KeyboardConfigINI.ParseError()){
        write_in_logs("Cannot read file " + get_filepath("KeyboardConfig"), get_filepath("DebugLogs"));
        return "CannotRead";
    }

    std::string tmpValue = KeyboardConfigINI.Get(targetSection, targetKey, "Cannot Find");

    if(tmpValue == "Cannot Find"){
        write_in_logs("Cannot find target Value " + get_filepath("KeyboardConfig"), get_filepath("DebugLogs"));
        return "CannotFind";
    }

    return tmpValue;
}

void clear_keyboardconfig(){
    clear_logs(get_filepath("KeyboardConfig"));
}

void write_keyboardconfig(KeyboardConfig targetConfig){
    std::ofstream file(get_filepath("KeyboardConfig"), std::ios::app);
    
    if(file.is_open()){
        file << "[" + targetConfig.section + "]\n";
        file << "Rotate = " + targetConfig.rotate + "\n";
        file << "Left = " + targetConfig.left + "\n";
        file << "Right = " + targetConfig.right + "\n";
        file << "Down = " + targetConfig.down + "\n";
        file << "FastDown = " + targetConfig.fastdown + "\n";
        file << "Pause = " + targetConfig.pause + "\n\n";
    }
}