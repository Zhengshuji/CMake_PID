#ifndef PID_H
#define PID_H

// ¿çÆ½Ì¨¶¯Ì¬¿â·ûºÅµ¼³öºê¶¨Òå£¨ºËĞÄĞŞ¸Ä£ºÖ§³Ö¶¯Ì¬¿â½Ó¿Úµ¼³ö£©
#ifdef _WIN32
    // Windows Æ½Ì¨
    #ifdef PID_CONTROLLER_EXPORTS
        // ¶¯Ì¬¿â±àÒëÊ±£¬µ¼³ö½Ó¿Ú
        #define PID_API __declspec(dllexport)
    #else
        // Íâ²¿³ÌĞòÊ¹ÓÃÊ±£¬µ¼Èë½Ó¿Ú
        #define PID_API __declspec(dllimport)
    #endif
#else
    // Unix/Linux/Mac Æ½Ì¨£¬Ä¬ÈÏµ¼³ö£¬¿Õºê¶¨Òå¼´¿É
    #define PID_API
#endif

#include <stdio.h>

// å…¼å®¹ C/C++ æ··åˆç¼–è¯‘ï¼ˆmain.cpp æ˜¯ C++ï¼Œpid_core.c æ˜¯ Cï¼‰
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief PID æ§åˆ¶å™¨åˆå§‹åŒ–
 * @param kp  æ¯”ä¾‹ç³»æ•°
 * @param ki  ç§¯åˆ†ç³»æ•°
 * @param kd  å¾®åˆ†ç³»æ•°
 * @param integral_limit  ç§¯åˆ†é™å¹…æœ€å¤§å€¼
 */
void pid_controller_init(double kp, double ki, double kd, double integral_limit);

/**
 * @brief PID æ§åˆ¶å™¨æ ¸å¿ƒè®¡ç®—
 * @param set_point  ç›®æ ‡å€¼
 * @param feedback  ç³»ç»Ÿåé¦ˆå€¼ï¼ˆå½“å‰è¾“å‡ºï¼‰
 * @return  æ§åˆ¶è¾“å‡ºé‡
 */
double pid_controller_calculate(double set_point, double feedback);

/**
 * @brief PID æ§åˆ¶ç»“æœæ‰“å°è¾“å‡º
 * @param set_point  ç›®æ ‡å€¼
 * @param feedback  ç³»ç»Ÿåé¦ˆå€¼
 * @param output  æ§åˆ¶è¾“å‡ºé‡
 */
void pid_controller_print_result(double set_point, double feedback, double output);

#ifdef __cplusplus
}
#endif

#endif // PID_H
