/**
 ****************************************************************************************************
 * @file        main.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2020-04-20
 * @brief       PWM 呼吸灯实验 (TIM3_CH2 -> PB5)
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 STM32F103开发板
 *
 ****************************************************************************************************
 */

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./BSP/TIMER/gtim.h"

extern TIM_HandleTypeDef g_timx_pwm_chy_handle;     /* 定时器x句柄 */

#define PWM_ARR         500U                        /* 自动重装载值, 与 gtim 初始化保持一致 */
#define PWM_MAX         (PWM_ARR - 1U)              /* 最大比较值 499 -> 占空比 ~100% */

/* LED 接法: 0 = 高电平点亮(PB5 -> 电阻 -> LED -> GND)
 *           1 = 低电平点亮(3.3V -> 电阻 -> LED -> PB5)
 * 呼吸方向反了就改这一个宏, 不用动其它代码 */
#define LED_ACTIVE_LOW  0

int main(void)
{
    uint16_t t   = 0;                               /* 时间轴, 0 ~ PWM_MAX */
    uint16_t ccr = 0;                               /* 实际写入的比较值 */
    uint8_t  dir = 1;                               /* 1: 渐亮  0: 渐暗 */

    HAL_Init();                                     /* 初始化HAL库 */
    sys_stm32_clock_init(RCC_PLL_MUL9);             /* 设置时钟, 72M */
    delay_init(72);                                 /* 初始化延时函数 */
    led_init();                                     /* 空操作: LED 只由 PB5 的 PWM 驱动 */
    gtim_timx_pwm_chy_init(PWM_ARR - 1, 72 - 1);    /* 2kHz PWM, 占空比 0~100% */

    while (1)
    {
        delay_ms(10);

        if (dir) t++;
        else     t--;

        if (t >= PWM_MAX) dir = 0;                  /* 到顶转为渐暗 */
        if (t == 0)       dir = 1;                  /* 到底转为渐亮 */

        /* 平方曲线(gamma≈2): 人眼感知亮度近似 占空比^(1/2.2),
         * 线性扫占空比会"很快就显得全亮, 后半程看不出变化",
         * 用平方映射后亮度的变化在视觉上才是均匀的 */
        ccr = (uint16_t)((uint32_t)t * t / PWM_MAX);

        /* 低电平点亮的 LED 取反, 让"亮"仍然对应曲线的高端 */
        if (LED_ACTIVE_LOW) ccr = (uint16_t)(PWM_MAX - ccr);

        __HAL_TIM_SET_COMPARE(&g_timx_pwm_chy_handle, TIM_CHANNEL_2, ccr);
    }
}
