#include "pid.h"
#include "pid_internal.h"

// 静态全局变量：PID 内部参数（仅当前编译单元可见，对应 PRIVATE）
static PID_Internal_Params g_pid_params = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};

// 实现 PUBLIC 接口：PID 初始化
void pid_controller_init(double kp, double ki, double kd, double integral_limit) {
    g_pid_params.kp = kp;
    g_pid_params.ki = ki;
    g_pid_params.kd = kd;
    g_pid_params.last_error = 0.0;
    g_pid_params.integral_sum = 0.0;
    g_pid_params.integral_limit = integral_limit;
}

// 实现 PUBLIC 接口：PID 核心计算
double pid_controller_calculate(double set_point, double feedback) {
    // 调用 PRIVATE 辅助函数：计算当前偏差
    double current_error = calc_pid_error(set_point, feedback);
    
    // 比例项计算
    double proportional = g_pid_params.kp * current_error;
    
    // 积分项计算（调用 PRIVATE 辅助函数：积分限幅）
    g_pid_params.integral_sum += current_error;
    g_pid_params.integral_sum = limit_pid_integral(g_pid_params.integral_sum, g_pid_params.integral_limit);
    double integral = g_pid_params.ki * g_pid_params.integral_sum;
    
    // 微分项计算
    double derivative = g_pid_params.kd * (current_error - g_pid_params.last_error);
    
    // 更新上一次偏差值
    g_pid_params.last_error = current_error;
    
    // 返回总控制输出
    return proportional + integral + derivative;
}

// 实现 PUBLIC 接口：PID 结果打印
void pid_controller_print_result(double set_point, double feedback, double output) {
    printf("=== PID Control Cycle ===\n");
    printf("Target: %.2f | Current Output: %.2f | Control Output: %.2f\n", 
           set_point, feedback, output);
    printf("=========================\n\n");
}
