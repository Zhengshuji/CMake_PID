# ==============================================================================
# 1. 全局基础配置（锁定版本、工程信息、编译标准，大型项目优先高版本CMake保证功能）
# ==============================================================================
cmake_minimum_required(VERSION 3.15 FATAL_ERROR) # 大型项目推荐3.15+，开启FATAL_ERROR强制版本

# 工程元信息配置（名称、版本、支持语言，清晰明了，便于后续打包/部署）
project(
    PIDController
    VERSION 1.0.0
    DESCRIPTION "A modular PID controller with CMake standard configuration"
    HOMEPAGE_URL "https://github.com"
    LANGUAGES C CXX # 支持C（PID核心）+ CXX（主程序）混合编译
)

# 全局编译标准配置（避免目标重复配置，大型项目常用，强制开启标准不兼容报错）
set(CMAKE_C_STANDARD 99)          # PID核心C文件采用C99标准
set(CMAKE_C_STANDARD_REQUIRED ON) # 强制要求C99，低版本编译器不支持则终止
set(CMAKE_C_EXTENSIONS OFF)       # 禁用编译器特定扩展，保证跨平台兼容性

set(CMAKE_CXX_STANDARD 11)        # 主程序C++文件采用C++11标准
set(CMAKE_CXX_STANDARD_REQUIRED ON) # 强制要求C++11
set(CMAKE_CXX_EXTENSIONS OFF)     # 禁用C++编译器特定扩展

# ==============================================================================
# 2. 目录变量定义（避免硬编码路径，便于目录结构调整，大型项目核心规范）
# ==============================================================================
# 根目录（内置变量CMAKE_SOURCE_DIR封装，增强可读性）
set(PROJECT_ROOT ${CMAKE_SOURCE_DIR})

# 公共目录（对外暴露的头文件、编译产物，统一管理）
set(PROJECT_INCLUDE_DIR ${PROJECT_ROOT}/include)    # 公开头文件目录
set(PROJECT_BIN_DIR ${PROJECT_ROOT}/bin)            # 可执行文件输出目录
set(PROJECT_LIB_DIR ${PROJECT_ROOT}/lib)            # 库文件输出目录

# 源码目录（模块化拆分，便于后续添加子模块，如pid、utils、driver等）
set(PROJECT_SRC_DIR ${PROJECT_ROOT}/src)            # 总源码目录
set(PID_MODULE_SRC_DIR ${PROJECT_SRC_DIR}/pid)      # PID模块源码目录

# ==============================================================================
# 3. 编译选项配置（跨平台兼容，区分编译器，大型项目注重代码质量与调试性）
# ==============================================================================
# 定义跨平台警告选项（开启严格警告，便于早期发现问题，大型项目必备）
#if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
#    # GCC/Clang 编译器
#    set(PID_COMMON_C_FLAGS "-Wall -Wextra -Wpedantic -Werror") # 开启所有警告并视为错误
#elseif(CMAKE_C_COMPILER_ID MATCHES "MSVC")
#    # Visual Studio 编译器
#    set(PID_COMMON_C_FLAGS "/W4 /WX") # 开启最高级别警告并视为错误
#endif()

#if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
#    set(PID_COMMON_CXX_FLAGS "-Wall -Wextra -Wpedantic -Werror")
#elseif(CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
#    set(PID_COMMON_CXX_FLAGS "/W4 /WX")
#endif()

# 应用编译选项（全局生效，也可针对目标单独配置，灵活扩展）
add_compile_options(
    $<$<COMPILE_LANGUAGE:C>:${PID_COMMON_C_FLAGS}>
    $<$<COMPILE_LANGUAGE:CXX>:${PID_COMMON_CXX_FLAGS}>
)

# ==============================================================================
# 4. 构建PID模块库（静态库，模块化封装，大型项目子模块优先构建为库）
# ==============================================================================
# 步骤4.1：收集PID模块源码（显式列出，比aux_source_directory更安全，避免意外包含无关文件）
# 大型项目不推荐aux_source_directory（易漏检/多检文件），优先file(GLOB)或显式列出
file(GLOB PID_MODULE_SOURCES ${PID_MODULE_SRC_DIR}/*.c) # 收集PID模块下所有.c文件

# 步骤4.2：创建PID静态库目标（模块化命名，便于后续链接第三方库）
add_library(PIDControllerCore STATIC ${PID_MODULE_SOURCES})

# 步骤4.3：设置库目标属性（版本、输出目录，便于部署和版本管理）
set_target_properties(PIDControllerCore PROPERTIES
    VERSION ${PROJECT_VERSION}          # 库版本号
    SOVERSION ${PROJECT_VERSION_MAJOR}  # 主版本号（Unix系统soname）
    ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_LIB_DIR} # 静态库输出目录（.a/.lib）
    OUTPUT_NAME "pidcontroller"         # 库文件名称（简化输出，如libpidcontroller.a）
)

# 步骤4.4：配置头文件目录（核心：PRIVATE/PUBLIC/INTERFACE分工，路径用变量避免硬编码）
target_include_directories(PIDControllerCore
    # PRIVATE：PID内部私有头文件（仅库自用，不传递，对应pid_internal.h）
    PRIVATE ${PID_MODULE_SRC_DIR}
    # PUBLIC：公开接口头文件（库自用+传递给依赖目标，对应pid.h）
    PUBLIC ${PROJECT_INCLUDE_DIR}
    # INTERFACE：系统模型接口（库不自用+仅传递，对应pid_system_model.hpp）
    INTERFACE ${PROJECT_INCLUDE_DIR}
)

# 步骤4.5：PID库专属编译选项（可选，如需单独配置，不影响全局，增强灵活性）
target_compile_definitions(PIDControllerCore PRIVATE PID_CONTROLLER_STATIC) # 私有宏定义

# ==============================================================================
# 5. 构建主可执行文件（依赖PID库，大型项目可执行文件单独配置，便于拆分多个工具）
# ==============================================================================
# 步骤5.1：收集主程序源码（显式指定，清晰明了，大型项目可执行文件源码通常较少）
set(MAIN_EXECUTABLE_SOURCES ${PROJECT_SRC_DIR}/main.cpp)

# 步骤5.2：创建可执行目标
add_executable(PIDControllerApp ${MAIN_EXECUTABLE_SOURCES})

# 步骤5.3：设置可执行文件属性（输出目录、名称，统一管理）
set_target_properties(PIDControllerApp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BIN_DIR} # 可执行文件输出目录（.exe/.out）
    OUTPUT_NAME "pidcontroller_app"             # 可执行文件名称
)

# 步骤5.4：链接PID库（PRIVATE：主程序依赖PID库，不传递给其他目标，符合依赖逻辑）
target_link_libraries(PIDControllerApp PRIVATE PIDControllerCore)

# 步骤5.5：主程序专属配置（可选，如需单独开启调试选项等）
target_compile_definitions(PIDControllerApp PRIVATE DEBUG_MODE)

# ==============================================================================
# 6. 安装规则配置（大型项目必备，便于部署、打包、集成到其他项目）
# ==============================================================================
# 步骤6.1：安装可执行文件（部署到系统/bin或自定义目录）
install(TARGETS PIDControllerApp
    RUNTIME DESTINATION bin  # 可执行文件安装目录（Unix：/usr/local/bin，Windows：C:/Program Files/PIDController/bin）
    CONFIGURATIONS Release   # 仅安装Release版本（大型项目通常区分Debug/Release）
)

# 步骤6.2：安装PID库文件（部署到系统/lib或自定义目录）
install(TARGETS PIDControllerCore
    ARCHIVE DESTINATION lib  # 静态库安装目录（Unix：/usr/local/lib，Windows：C:/Program Files/PIDController/lib）
    CONFIGURATIONS Release
)

# 步骤6.3：安装公开头文件（部署到系统/include，便于其他项目引用）
install(DIRECTORY ${PROJECT_INCLUDE_DIR}/
    DESTINATION include/pidcontroller  # 头文件安装子目录（避免与其他项目冲突）
    FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp" # 仅安装头文件
)

# ==============================================================================
# 7. 附加配置（可选，大型项目常用，便于调试和扩展）
# ==============================================================================
# 打印配置信息（便于调试，查看当前构建环境和路径配置）
message(STATUS "=============================================")
message(STATUS "Project: ${PROJECT_NAME} ${PROJECT_VERSION}")
message(STATUS "CMake Version: ${CMAKE_VERSION}")
message(STATUS "C Compiler: ${CMAKE_C_COMPILER}")
message(STATUS "CXX Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "Include Directory: ${PROJECT_INCLUDE_DIR}")
message(STATUS "Binary Directory: ${PROJECT_BIN_DIR}")
message(STATUS "Library Directory: ${PROJECT_LIB_DIR}")
message(STATUS "=============================================")
