#include "pid.h"
#include "pid_system_model.hpp"
// #include "pid_internal.h"  // 编译报错：无法访问 PID 内部私有头文件（验证 PRIVATE 不传递）

// 实现 INTERFACE 声明的开环系统模型（PID 模块不自用，仅外部实现）
double open_loop_system_update(double current_output, double control_output) {
    // 系统更新公式：y(n+1) = y(n) + u(n)
    return current_output + control_output;
}

int main() {
    // 1. 初始化 PID 控制器参数
    const double KP = 0.5;
    const double KI = 0.1;
    const double KD = 0.05;
    const double INTEGRAL_LIMIT = 100.0;
    pid_controller_init(KP, KI, KD, INTEGRAL_LIMIT);
    
    // 2. 设定控制目标与初始系统状态
    const double TARGET_VALUE = 50.0;
    double current_system_output = 0.0;  // 初始输出 y(0) = 0
    
    // 3. 迭代运行 PID 控制与系统仿真
    const int CONTROL_CYCLES = 20;
    for (int i = 0; i < CONTROL_CYCLES; ++i) {
        // 3.1 调用 PUBLIC 接口：PID 控制计算
        double control_output = pid_controller_calculate(TARGET_VALUE, current_system_output);
        
        // 3.2 调用 INTERFACE 实现：系统状态更新
        double next_system_output = open_loop_system_update(current_system_output, control_output);
        
        // 3.3 调用 PUBLIC 接口：打印本次控制结果
        pid_controller_print_result(TARGET_VALUE, current_system_output, control_output);
        
        // 3.4 更新系统当前输出，进入下一个周期
        current_system_output = next_system_output;
    }
    
    return 0;
}
