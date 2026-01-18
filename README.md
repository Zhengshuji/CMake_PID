test for cmake and git

# PID 控制器 CMake 示例
一个基于 CMake 构建的 PID 控制器示例，包含 C/C++ 混合编译，清晰体现构建配置的传递性分工。

## 工程介绍
1.  功能：实现经典 PID 控制算法，搭配开环系统模型进行仿真，输出控制过程结果。
2.  构建工具：CMake（跨平台，支持 Windows/Linux/Mac）。
3.  语言：C（PID 核心实现）+ C++（程序入口+系统模型）。
4.  核心分工：贴合 CMake `PRIVATE/PUBLIC/INTERFACE` 配置逻辑，封装性良好。

## 目录结构说明
pid_controller/
├── CMakeLists.txt # CMake 构建配置文件
├── README.md # 工程说明文档
├── include/ # 公开头文件目录（对外暴露）
│ ├── pid.h # PID 控制器公开接口
│ └── pid_system_model.hpp # 开环系统模型纯声明
└── src/ # 源码目录
├── main.cpp # 程序入口（系统仿真 + PID 调用）
└── pid/ # PID 核心实现目录（内部私有）
├── pid_core.c # PID 算法核心实现
└── pid_internal.h # PID 内部私有配置（不对外暴露）

## 构建步骤（命令行通用）
1.  进入工程根目录，创建并进入构建目录：
    mkdir build && cd build
2、配置 CMake，生成构建文件：
    cmake ..
3、编译构建工程：
    cmake --build .