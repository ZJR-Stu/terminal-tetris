# 命令行风格的俄罗斯方块小游戏

## 一、项目概况
本项目核心由 C++ 开发而成，TUI 基于 Windows Terminal，以命令行形式呈现简单俄罗斯方块。目前仅实现基础功能、计分机制、基础难度划分等功能，后续希望添加音乐、键盘配置、计分排行榜等内容。

**请注意：** 本项目仅仅是大学生初次自学面向对象编程的小项目，代码不具备应用价值。

## 二、目录
```txt
data/                       # 存储的数据
├── config/                 # 保存的键盘配置
└── users/                  # 用户数据（得分等）
include/                    # 包含的外部库
src/                        # 源代码
├── Config/                 # 配置部分
├── Core/                   # 棋盘和物块
├── Game/                   # 游戏逻辑
└── Utils/                  # 通用代码
```

## 三、构建
本项目没有使用 CMake 等构建工具，通过运行下面的命令手动编译。
```bash
g++ include/ini.c include/cpp/INIReader.cpp src/Config/KeyboardConfig.cpp src/main.cpp src/Utils/FileUtils.cpp src/Utils/ConsoleUtils.cpp src/Core/Board.cpp src/Core/Piece.cpp src/Game/GameLoop.cpp src/Game/Game.cpp src/Game/GameMenu.cpp -static -o "Tetris v1.0.exe"
```

编译后输入命令运行 `Tetris v1.0.exe`
```bash
Tetris v1.0.exe
```

## 四、