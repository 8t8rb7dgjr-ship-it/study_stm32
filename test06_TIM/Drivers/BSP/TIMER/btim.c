#include "./BSP/TIMER/btim.h"
#include "./BSP/LED/led.h"

TIM_HandleTypeDef g_timx_handle;
/*定时器中断初始化函数*/
void btim_timx_int_init(uint16_t arr , uint16_t psc)
{
	  g_timx_handle.Instance = TIM2;
	  g_timx_handle.Init.Prescaler = psc;
	  g_timx_handle.Init.Period = arr;
    HAL_TIM_Base_Init(&g_timx_handle);
	
	  HAL_TIM_Base_Start_IT(&g_timx_handle);
}

/*定时器基础MSP初始化函数*/
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM2)
		{
		    __HAL_RCC_TIM2_CLK_ENABLE();
			  HAL_NVIC_SetPriority(TIM2_IRQn ,1 ,3);
			  HAL_NVIC_EnableIRQ(TIM2_IRQn);
		}
}

/*定时器2中断服务函数*/
void TIM2_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&g_timx_handle);
}

/*定时器溢出中断回调函数*/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	  /*若多个定时器共用,不判断会造成逻辑混乱*/
    if(htim->Instance == TIM2)                     
		{
		    LED0_TOGGLE();
		}
}
 