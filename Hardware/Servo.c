/*
输入角度，转换为CCR，不能用0ms代表0°
0		500		
180		2500	

*/

#include "stm32f10x.h"                  // Device header

#include "PWM.h"

void Servo_Init(void)
{
	PWM_Servo_Init();
}

void Servo_SetAngle(uint8_t Angle)	
{
	PWM_SetCompare3_TIM3(Angle * 2000 / 180 + 500);		// 整数运算先乘后除，避免被截断为0
}
