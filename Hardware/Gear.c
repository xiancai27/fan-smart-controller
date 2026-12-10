#include "stm32f10x.h"                  // Device header

#include "OLED.h"
#include "Key.h"
#include "Motor.h"
#include "Swing.h"
#include "InfraredSensor.h"

static uint8_t Gear = 0;								// 挡位
static int16_t Speed = 0;										// 速度

void Gear_Init(void)
{
	Motor_Init();
}

void Gear_Control(void)	
{
	/* 三档调速 */							
	// TT、130直流电机的额定电压是6v
	// PWM占空比最高为：6v / 8.4v = 72%
	if (Key_Gear() == 1)	   							// 按下按钮
	{
		Infrared_Enabled = 0;							// 退出红外模式
		OLED_ShowString(1, 1, "MODE: NORMAL    ");
		
		Gear ++;
		if (Gear > 3)									// 复位（状态机把if放开头）
		{
			Gear = 0;
		}
		switch(Gear)        							// 换挡与速度隔离 
		{
			case 0:
				Speed = 0;								// 初始态永远放开头
				
				Swing_Enabled = 0;						// 关闭摇头

				OLED_ShowString(2, 8, "    ");		
				OLED_ShowString(2, 8, "OFF ");		
				break;     								// 易忘
			case 1:
				Speed = 24;
				OLED_ShowString(2, 8, "    ");		
				OLED_ShowString(2, 8, "30% ");	
				break;     
			case 2:
				Speed = 48;
				OLED_ShowString(2, 8, "    ");		
				OLED_ShowString(2, 8, "60% ");	
				break;    
			case 3:
				Speed = 72;
				OLED_ShowString(2, 8, "    ");		
				OLED_ShowString(2, 8, "100%");	
				break;  				
		}	
		// 若把if放末尾，当Gear = 4时虽然归0，但同时会错过case0
		
		// 若在开头在Gear ++后对Gear %= 4取模，让状态机永远在0~3，但会有可读性差，不易  维护的缺点		
	}
	
	if (Infrared_Enabled == 1)
	{
		Motor_SetSpeed_A(15);	
		Swing_Enabled = 1;	
		
		OLED_ShowString(1, 1, "MODE: INFRARED  ");		// 开启智能模式同时摇头
		OLED_ShowString(2, 1, "SPEED: 15%      ");
		OLED_ShowString(3, 1, "SWING: ON       ");
	}
	else
	{
		Motor_SetSpeed_A(Speed);		
	}
}

int8_t Gear_GetCurrentSpeed(void)
{
	return Speed;
}
