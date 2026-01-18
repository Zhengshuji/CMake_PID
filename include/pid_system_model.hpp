#ifndef PID_SYSTEM_MODEL_HPP
#define PID_SYSTEM_MODEL_HPP

/**
 * @brief 开环系统模型纯声明（仅提供接口，由外部实现）
 * 系统更新公式：y(n+1) = y(n) + u(n)
 * @param current_output  当前系统输出 y(n)
 * @param control_output  当前 PID 控制输出 u(n)
 * @return                下一刻系统输出 y(n+1)
 */
double open_loop_system_update(double current_output, double control_output);

#endif // PID_SYSTEM_MODEL_HPP
