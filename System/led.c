#include "stm32f10x.h"                  // Device header
#define  GPIO_L  GPIO_Pin_0
#define	 GPIO_R  GPIO_Pin_1


void led_init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIO_Instructure;
	GPIO_Instructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_Instructure.GPIO_Pin=GPIO_L|GPIO_R;
	GPIO_Instructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Instructure);
}

void turn_on(void)
{
	GPIO_ResetBits(GPIOA,GPIO_L);//复位，低电平
	GPIO_ResetBits(GPIOA,GPIO_R);
	
}

void turn_off(void)
{
	GPIO_SetBits(GPIOA,GPIO_L);
	GPIO_SetBits(GPIOA,GPIO_R);
}

uint8_t ledbit(void)
{
	if(GPIO_ReadOutputDataBit(GPIOA,GPIO_L))
	{
		return 1;
	}else return 0;
}
