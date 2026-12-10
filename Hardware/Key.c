//按键，一端接单片机引脚，一端接GND

#include "stm32f10x.h"                  // Device header

#include "Delay.h"

void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);	
	GPIO_InitTypeDef GPIO_Initstructure;		
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_IPU;				// 上拉输入，与ReadInputDataBit连用
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;		
	GPIO_Init(GPIOB, &GPIO_Initstructure);
}

/* 薄膜开关：默认断开，按下接通 */
static uint8_t Key_Tactile(uint16_t GPIO_Pin)					// 消抖：按下一次（按下 → 等待 → 松手） 									
{	
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin) == 0)			// 为0，因为这里是上拉输入，按下瞬间会接地
	{
		Delay_ms(15);												
		while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin) == 0);		// 一直循环，直到被打破
		Delay_ms(15);					

		return 1;	
	}
	return 0;
}

/* 摇头 */
uint8_t Key_Swing(void)
{
    return Key_Tactile(GPIO_Pin_1);
}                                                                                                                                                                                     

/* 挡位 */
uint8_t Key_Gear(void)
{
    return Key_Tactile(GPIO_Pin_11);
}
