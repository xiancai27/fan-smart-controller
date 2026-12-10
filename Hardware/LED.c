#include "stm32f10x.h"                  // Device header

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);	//打开时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_Initstructure;		//为结构体命名
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA,&GPIO_Initstructure);		//把GPIO_Initstructure配置进寄存器GPIOA
	//GPIO_Initstructure.GPIO_Pin = GPIO_Pin_1;
	GPIO_Init(GPIOB,&GPIO_Initstructure);
	
	GPIO_SetBits(GPIOA, GPIO_Pin_0 | GPIO_Pin_1);	//引脚初始化（默认是低电平，会导致小灯全亮）
	GPIO_SetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1);
}

void LED_Set(uint8_t LED_Choose,uint8_t LED_On)
{
	switch(LED_Choose)
	{
		case 1:
			switch(LED_On)
			{				
				case 1:GPIO_ResetBits(GPIOA,GPIO_Pin_0);break;		//低电平：亮
				case 0:GPIO_SetBits(GPIOA,GPIO_Pin_0);break;						
			}
			break;
		case 2:
			switch(LED_On)
			{
				case 1:GPIO_ResetBits(GPIOA,GPIO_Pin_1);break;		
				case 0:GPIO_SetBits(GPIOA,GPIO_Pin_1);break;				
			}
			break;
		case 3:
			switch(LED_On)
			{
				case 1:GPIO_ResetBits(GPIOB,GPIO_Pin_0);break;
				case 0:GPIO_SetBits(GPIOB,GPIO_Pin_0);break;				
			}
			break;
		case 4:
			switch(LED_On)
			{
				case 1:GPIO_ResetBits(GPIOB,GPIO_Pin_1);break;
				case 0:GPIO_SetBits(GPIOB,GPIO_Pin_1);break;			
			}
			break;
			
	}

}

