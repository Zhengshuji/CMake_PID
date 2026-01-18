cmake_minimum_required(VERSION 3.10)
project(PIDControllerDemo VERSION 1.0 LANGUAGES C CXX)

# 步骤 1：构建 PID 静态库（自然命名：PIDController）
aux_source_directory(./src/pid PID_LIB_SOURCES)
add_library(PIDController STATIC ${PID_LIB_SOURCES})

# 步骤 2：配置头文件目录（核心：PRIVATE/PUBLIC/INTERFACE 分工，命名自然）
target_include_directories(PIDController
    # PRIVATE：PID 内部私有头文件目录（仅库自用，不传递）
    PRIVATE   ./src/pid
    # PUBLIC：PID 公开接口头文件目录（库自用，且传递给外部）
    PUBLIC    ./include
    # INTERFACE：系统模型接口目录（库不自用，仅传递给外部）
    INTERFACE ./include
)

# 步骤 3：构建可执行文件（自然命名：PIDControllerApp）
add_executable(PIDControllerApp ./src/main.cpp)

# 步骤 4：链接 PID 库到可执行文件
target_link_libraries(PIDControllerApp PRIVATE PIDController)

# 步骤 5：配置编译标准（兼容 C/C++ 混合编译）
target_compile_features(PIDControllerApp PRIVATE cxx_std_11)
target_compile_features(PIDController PRIVATE c_std_99)
