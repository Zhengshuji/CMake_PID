#ifndef PID_INTERNAL_H
#define PID_INTERNAL_H

#include <math.h>

// PID 内部私有参数结构体（仅 PID 模块内部使用）
typedef struct {
    double kp;              // 比例系数
    double ki;              // 积分系数
    double kd;              // 微分系数
    double last_error;      // 上一次偏差值
    double integral_sum;    // 积分累积值
    double integral_limit;  // 积分限幅（防止积分饱和）
} PID_Internal_Params;

// PID 内部辅助函数：计算当前偏差（仅内部调用）
static inline double calc_pid_error(double set_point, double feedback) {
    return set_point - feedback;
}

// PID 内部辅助函数：积分值限幅（仅内部调用）
static inline double limit_pid_integral(double integral, double limit) {
    if (integral > fabs(limit)) {
        return fabs(limit);
    } else if (integral < -fabs(limit)) {
        return -fabs(limit);
    }
    return integral;
}

#endif // PID_INTERNAL_H
