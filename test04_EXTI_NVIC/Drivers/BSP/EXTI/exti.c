#include "./BSP/EXTI/exti.h"
#include "./SYSTEM/delay/delay.h"

void exti_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;
	  __HAL_RCC_GPIOA_CLK_ENABLE();
  
   

    gpio_init_struct.Pin = GPIO_PIN_0;                   /* LED0引脚 */
    gpio_init_struct.Mode = GPIO_MODE_IT_FALLING;            /*上升沿 */
    gpio_init_struct.Pull = GPIO_PULLUP;                    /* 下拉 */
    HAL_GPIO_Init(GPIOA, &gpio_init_struct);

    HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0); 
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);	
	
}

void EXTI0_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    delay_ms(20);
	  if (GPIO_Pin == GPIO_PIN_0)
		{
		  if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0)==0)
				HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
		}

}