#ifndef PID_H
#define PID_H

#include <stdio.h>

// 兼容 C/C++ 混合编译（main.cpp 是 C++，pid_core.c 是 C）
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief PID 控制器初始化
 * @param kp  比例系数
 * @param ki  积分系数
 * @param kd  微分系数
 * @param integral_limit  积分限幅最大值
 */
void pid_controller_init(double kp, double ki, double kd, double integral_limit);

/**
 * @brief PID 控制器核心计算
 * @param set_point  目标值
 * @param feedback  系统反馈值（当前输出）
 * @return  控制输出量
 */
double pid_controller_calculate(double set_point, double feedback);

/**
 * @brief PID 控制结果打印输出
 * @param set_point  目标值
 * @param feedback  系统反馈值
 * @param output  控制输出量
 */
void pid_controller_print_result(double set_point, double feedback, double output);

#ifdef __cplusplus
}
#endif

#endif // PID_H
