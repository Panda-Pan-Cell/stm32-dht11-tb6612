#include "tb6612.h"

 
void MOTOR_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(MOTOR_CLK, ENABLE ); //配置时钟
	
	GPIO_InitStructure.GPIO_Pin = MOTOR_AIN1_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(MOTOR_AIN1_GPIO_PORT,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = MOTOR_AIN2_GPIO_PIN;
	GPIO_Init(MOTOR_AIN2_GPIO_PORT,&GPIO_InitStructure);
 
	PWM_Init();
 
}
 
 
void PWM_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); 
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = MOTOR_PWMA_GPIO_PIN;  
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MOTOR_PWMA_GPIO_PORT, &GPIO_InitStructure);
	//配置实际单元
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;		//时钟分频
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;		//计数模式
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;			//自动重装ARR	分辨率
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;		//预分频PSC	
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);		//给结构体赋予初值 
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;			//CCR
	TIM_OC3Init(TIM2,&TIM_OCInitStructure);
	
	TIM_Cmd(TIM2,ENABLE);
}	
 
void PWM_SetCompare3(uint16_t compare)
{
	TIM_SetCompare3(TIM2,compare);
}
 
// 修改原函数
void Motor_SetSpeed(int8_t Speed)
{
    if(Speed > 0)  // 只处理正转
    {
        GPIO_SetBits(MOTOR_AIN1_GPIO_PORT, MOTOR_AIN1_GPIO_PIN);
        GPIO_ResetBits(MOTOR_AIN2_GPIO_PORT, MOTOR_AIN2_GPIO_PIN);
        PWM_SetCompare3(Speed);
    }
    else if(Speed < 0)  // 反转
    {
        GPIO_ResetBits(MOTOR_AIN1_GPIO_PORT, MOTOR_AIN1_GPIO_PIN);
        GPIO_SetBits(MOTOR_AIN2_GPIO_PORT, MOTOR_AIN2_GPIO_PIN);
        PWM_SetCompare3(-Speed);
    }
    else  // Speed == 0，停止
    {
		GPIO_ResetBits(MOTOR_AIN1_GPIO_PORT, MOTOR_AIN1_GPIO_PIN);
		GPIO_ResetBits(MOTOR_AIN2_GPIO_PORT, MOTOR_AIN2_GPIO_PIN);
		PWM_SetCompare3(0);
    }
}



