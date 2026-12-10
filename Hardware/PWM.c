/*
定时器：0~65535
  CNT：计数器寄存器，记录当前计数值
  ARR：自动重装寄存器，决定CNT的终点值（同时决定频率、占空比）
  PSC：预分频寄存器，决定CNT的速度（每隔PSC+1次CNT计数一次，通常选72 - 1方便计算）
  CCR：捕获/比较寄存器，决定高电平维持多久（输出比较和输入捕获共用）
  PSC和ARR决定频率 = 72000000 / (ARR + 1) / (PSC + 1)
  CCR和ARR决定占空比 = CCR / (ARR + 1)

舵机频率必须是50Hz，直流电机频率在10kHz左右
同一定时器不同通道的PWM频率一致，占空比自定义

*/

#include "stm32f10x.h"                  // Device header

/* 直流电机PWM初始化（指定多通道） */
void PWM_Motor_Init(void)										// 私有函数作用域为当前.c，方便模块化封装
{
	//配置GPIO			
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_InitTypeDef GPIO_Initstructure;		
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_AF_PP;		
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_Init(GPIOA, &GPIO_Initstructure);			
	
	//打开时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);	
	
	//使用内部时钟
	TIM_InternalClockConfig(TIM2);		
	
	//选择时基单元（定时1s）
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;			// 不分频
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;		// 向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;						// 改	ARR：72M / 72 / X = 10000	X = 100
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;					// 改	PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;				// 重复计数器（高级定时器才有）
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

	//配置PWM（带N的参数属于高级定时器）
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);		
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;					// 输出比较模式选择
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;			// 有效电平为高电平
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;	 								// 改	CCR（封装为函数，方便修改）	
	TIM_OC3Init(TIM2, &TIM_OCInitStructure);							// 改	配置PWMA（TIM2CH3）
	TIM_OC4Init(TIM2, &TIM_OCInitStructure);							// 改	配置PWMB（TIM2CH4）

	//启动定时器
	TIM_Cmd(TIM2,ENABLE);												// 改
}

/* 舵机PWM初始化（指定单通道） */
void PWM_Servo_Init(void)										// 私有函数作用域为当前.c，方便模块化封装
{
	//配置GPIO			
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitTypeDef GPIO_Initstructure;		
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_AF_PP;		
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_Init(GPIOB, &GPIO_Initstructure);			
	
	//打开时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);	
	
	//使用内部时钟
	TIM_InternalClockConfig(TIM3);		
	
	//选择时基单元（定时1s）
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;			// 不分频
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;		// 向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 20000 - 1;					// 改	ARR：72M / 72 / X = 50		X = 20000
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;					// 改	PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;				// 重复计数器（高级定时器才有）
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

	//配置PWM（带N的参数属于高级定时器）
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);		
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;					// 输出比较模式选择
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;			// 有效电平为高电平
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;	 								// 改	CCR（封装为函数，方便修改）
	TIM_OC3Init(TIM3, &TIM_OCInitStructure);							// 改	TIM_OCXInit代表通道X，调用时再指定TIM

	//启动定时器
	TIM_Cmd(TIM3,ENABLE);												// 改
}	

/* 封装修改CCR的函数 */
void PWM_SetCompare3_TIM2(uint16_t Compare)		// CCR寄存器		占空比 = CCR / (ARR + 1) = CCR / 100
{
	TIM_SetCompare3(TIM2, Compare);				// PA2（TIM2CH3）	TIM_SetCompareX代表CCR的通道X	
}

void PWM_SetCompare3_TIM3(uint16_t Compare)		// CCR寄存器		占空比 = CCR / (ARR + 1) = CCR / 20000
{
	TIM_SetCompare3(TIM3, Compare);				// PB1（TIM3CH3）	TIM_SetCompareX代表CCR的通道X	
}
