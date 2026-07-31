#ifndef __TB6612_H
#define __TB6612_H
#include "stm32f10x.h"

// 时钟
#define MOTOR_CLK    (RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB)

// AIN1, AIN2 — 接GPIOB的4、5脚
#define MOTOR_AIN1_GPIO_PIN     GPIO_Pin_4
#define MOTOR_AIN2_GPIO_PIN     GPIO_Pin_5
#define MOTOR_AIN1_GPIO_PORT    GPIOB
#define MOTOR_AIN2_GPIO_PORT    GPIOB

// PWMA — 改成PA2，对应TIM2_CH3
#define MOTOR_PWMA_GPIO_PIN     GPIO_Pin_2
#define MOTOR_PWMA_GPIO_PORT    GPIOA

void MOTOR_Init(void);
void PWM_Init(void);
void Motor_SetSpeed(int8_t Speed);
 
#endif

