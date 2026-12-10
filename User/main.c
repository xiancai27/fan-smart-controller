/*
接线
	降压
		IN：输入
		OUT：输出
	电机驱动
		3V3：SBDY
		PA2（TIM2CH3）
		PA4：AIN1
		PA5：AIN2
		VM：18650*2，串，8.4V
		AO：电机
	舵机
		PB0（TIM3CH3）			
	按键
		PB1：摇头
		PB11：挡位
	红外线
		PB14：反射式
		
*/

#include "stm32f10x.h"                  // Device header

#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "Servo.h"
#include "Gear.h"
#include "Motor.h"
#include "Swing.h"
#include "InfraredSensor.h"

int main(void)
{		
	Key_Init();
	OLED_Init();
	Motor_Init();	
	Servo_Init();
	InfraredSensor_Init();	
	
	OLED_ShowString(1, 1, "MODE: NORMAL    ");				// 普通、智能模式
	OLED_ShowString(2, 1, "SPEED: OFF      ");				// 速度（旋转编码器）、挡位
	OLED_ShowString(3, 1, "SWING: OFF      ");				// 摇头
	
	while(1)
	{
		Swing_Control();
		Gear_Control(); 
		
		InfraredSensor_Control();							// 智能（红外）模式

		Delay_ms(10);
	}
}
