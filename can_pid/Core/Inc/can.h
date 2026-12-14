#ifndef __CAN_H
#define __CAN_H
#include <stdint.h>

/* 调试用全局量，Keil 的 Watch 窗口直接加这几个名字 */
extern int16_t  g_speed;      /* 转速 rpm */
extern int16_t  g_current;    /* 实际电流原始值 */
extern uint16_t g_angle;      /* 单圈机械角 0~8191 */
extern uint8_t  g_temp;       /* 温度 ℃ */
extern uint8_t  g_id;         /* 实际收到的电调 ID，应为 1 */

void    CAN_Init(void);
void    CAN_ReadMotor(void);
void    CAN_SendCurrentAll(int16_t cur);
uint8_t CAN_MotorOnline(void);

#endif
