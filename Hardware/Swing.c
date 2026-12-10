#include "stm32f10x.h"                  // Device header

#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "Gear.h"
#include "Servo.h"

#define SWING_MODE 		0							// 0：当前位置停	1：中间位置停
#define SWING_SPEED		30							// 摇头速度（ms）

uint8_t Angle = 90;									// 上电居中（不放入Init,避免持续调用摇摆）
uint8_t Swing_Enabled = 0;							// 摇头标志位
int8_t Direction = 1;								// 为1正转，为-1反转					
	
void Swing_Init(void)
{
	Servo_Init();
}

void Swing_Control(void)	
{
	if (Key_Swing() == 1)							// 按下摇头键
	{
		if (Gear_GetCurrentSpeed() > 0)
		{
			Swing_Enabled = !Swing_Enabled;			// 每次按下，摇头标志位取反
		}
		else
		{
			Swing_Enabled = 0;						// V = 0不摇头
		}
	}
	
	if (Swing_Enabled == 1)							// 开启摇头
	{
		OLED_ShowString(3, 1, "SWING: ON       ");		
		Angle += Direction;						
		if (Angle >= 145)
		{
			Angle = 145;
			Direction = -1;							// 变为反转
		}
		else if (Angle <= 35)	
		{
			Angle = 35;
			Direction = 1;							// 变为正转
		}
		Servo_SetAngle(Angle);	
		Delay_ms(SWING_SPEED);						// 摇头速度
	}	
	else 											// 关闭摇头
	{
		OLED_ShowString(3, 1, "SWING: OFF      ");	
		
		// 当前位置停
		if (SWING_MODE == 0)
		{
			Servo_SetAngle(Angle);
			Delay_ms(SWING_SPEED);
		}
		// 中间位置停
		else if (SWING_MODE == 1)
		{
			if (Angle != 90)
			{
				if (Angle > 90)
				{
					Angle --;
				}
				else
				{
					Angle ++;				
				}
				Servo_SetAngle(Angle);	
				Delay_ms(SWING_SPEED);			// 摇头速度
			}
		}
	}
}
