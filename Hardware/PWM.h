#ifndef __PWM_H
#define __PWM_H

void PWM_Motor_Init(void);
void PWM_Servo_Init(void);

void PWM_SetCompare3_TIM2(uint16_t Compare);	
void PWM_SetCompare4_TIM2(uint16_t Compare);	
void PWM_SetCompare3_TIM3(uint16_t Compare);	

#endif
