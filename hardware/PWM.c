#include "stm32f10x.h"                  // Device header

#define PID_KP  3.0f    // 比例系数
#define PID_KI  0.05f   // 积分系数
#define PID_KD  5.0f    // 微分系数
#define MAX_POWER 50
#define GPIO_PWM1 GPIO_Pin_0 
#define GPIO_PWM2 GPIO_Pin_1 

/* PID 状态变量 */
static float integral = 0.0f;
static short last_error = 0;

void PWM_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	
	GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_PWM1| GPIO_PWM2;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 100;		//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;		//PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef OC1_InitStructure;
    TIM_OCStructInit(&OC1_InitStructure);
    OC1_InitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    OC1_InitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    OC1_InitStructure.TIM_OutputState = TIM_OutputState_Enable;
    OC1_InitStructure.TIM_Pulse = 0;                     // CCR
    TIM_OC1Init(TIM2, &OC1_InitStructure);
	
	TIM_OCInitTypeDef OC2_InitStructure;
    TIM_OCStructInit(&OC2_InitStructure);
    OC2_InitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    OC2_InitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    OC2_InitStructure.TIM_OutputState = TIM_OutputState_Enable;
    OC2_InitStructure.TIM_Pulse = 0;                     // CCR
    TIM_OC2Init(TIM2, &OC2_InitStructure);

    TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);
    TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM2, ENABLE);
	
	TIM_Cmd(TIM2, ENABLE);
}


void PWM_SetCompare1(uint16_t Compare)
{
	TIM_SetCompare1(TIM2, Compare);
}

void Set_HeaterPower(uint8_t power)
{
    uint16_t compare;

    if(power > 100)
        power = 100;

    compare = power;

    TIM_SetCompare1(TIM2, compare);
    TIM_SetCompare2(TIM2, compare);
}

int16_t PID_Compute(short target, short measured)
{
    short error = target - measured;       // 误差（×10°C）
    float p_power, i_power, d_power;
    float output;
    
    // 比例项,温度越底，功率等比例变小
    p_power = PID_KP * (float)error;
    
    // 积分项，计算维持平衡需功率（误差太大时不积分，防饱和）
    if(error < 100 && error > -100)  // 误差在 ±10°C 以内才积分
    {
        integral += (float)error;
        // 积分限幅
        if(integral > 200.0f)  integral = 200.0f;
        if(integral < -50.0f)  integral = -50.0f;
    }
    else
    {
        integral = 0.0f;  // 误差大时清空积分
    }
    i_power= PID_KI * integral;
    
    // 微分项，误差变化率过快，下次功率等比例变小
    d_power = PID_KD * (float)(error - last_error);
    last_error = error;
    
    // PID 输出
    output = p_power + i_power + d_power;
    
    // 输出限幅到 [0, MAX_POWER]
    if(output > MAX_POWER)  output = MAX_POWER;
    if(output < 0.0f)       output = 0.0f;
    
    return (int16_t)output;
}


