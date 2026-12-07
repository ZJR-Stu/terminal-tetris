# 命令行风格的俄罗斯方块小游戏

## 项目概况
本项目核心由 C++ 开发而成，TUI 基于 Windows Terminal，以命令行形式呈现简单俄罗斯方块。目前仅实现基础功能、计分机制、基础难度划分等功能，后续希望添加音乐、键盘配置、计分排行榜等内容。

**请注意：** 本项目仅仅是大学生初次自学面向对象编程的小项目，代码不具备应用价值。

![游戏游玩画面截图](docs/images/ScreenShot.png)

## 目录
```txt
data/                       # 存储的数据
├── config/                 # 保存的键盘配置
└── users/                  # 用户数据（得分等）
include/                    # 包含的库
src/                        # 源代码
├── Config/                 # 配置部分
├── Core/                   # 棋盘和物块
├── Game/                   # 游戏逻辑
└── Utils/                  # 通用代码
```

## 构建
本项目使用 CMake 构建工具，需要 CMake ≥ 3.15 ，通过运行下面的命令编译。
```bash
cmake -S . -B build
cmake --build build --config Release
```

两条命令在 `build.bat` 有包装，因此直接运行下面命令也可以构建。
```bash
build
```

构建完成后可执行文件位于：
```
tetris/tetris.exe               # Release
build/debug/tetris.exe          # Debug
```

为了防止 exe 文件被其他 Terminal 打开，或者相对路径解析错误，这里建议用 `run.bat` 启动 exe，同目录下终端运行即可。
```bash
run
```

## 特性
- 纯终端渲染
- 支持暂停、重开、下一个方块预览
- 依赖 Windows 10/11（依赖 Windows Console API），暂不支持 Linux/MacOS

## 默认操作
| 按键 | 功能 |
| --- | --- |
| A / D | 左右移动 |
| S | 软降 |
| Space | 旋转 |
| Enter | 硬降 |
| P | 暂停 |
| Esc | 退出 |

## LICENSE
MIT