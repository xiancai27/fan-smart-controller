/*
红外传感器：低电平有效
	反射式：平时1		靠近0
	对射式：平时1		遮挡0
		
*/

#include "stm32f10x.h"                  // Device header

#include "OLED.h"
#include "Motor.h"
#include "Swing.h"

#define ENABLE_INFRARED_MODE	0							// 红外模式，0：关闭，1：开启

uint8_t Infrared_Enabled = 0;															

void InfraredSensor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	
 	
	GPIO_InitTypeDef GPIO_InitStructure;		
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;		
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;		
	GPIO_Init(GPIOB, &GPIO_InitStructure);			
}

void InfraredSensor_Control(void)	
{
	if (ENABLE_INFRARED_MODE == 1)							// 开启红外模式才识别红外传感器 
	{
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0)
		{
			Infrared_Enabled = 1;										
		}
	}
	else
	{
		Infrared_Enabled = 0;
	}
}
