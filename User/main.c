#include "stm32f10x.h"  
#include <stdio.h>
#include "Delay.h"
#include "oled.h"
#include "led.h"
#include "key.h"
#include "dht11.h"
#include "tb6612.h"

#define GPIO_KEY1 GPIO_Pin_0
#define bgap 10
#define sgap 5

uint8_t temp, humi;
 
int main(void)
{ 
    SystemInit();
    led_init();
    key_init(); 
    turn_off();
    OLED_Init();
	MOTOR_Init();
    
    Delay_ms(1000);
    
    while(DHT11_Init())
    {
        OLED_ShowString(1,1,"DHT11 ERR!");
        Delay_ms(1000);
    }
    OLED_Clear();
    
    while (1)
    {
        // 读取DHT11数据
        DHT11_Read_Data(&temp, &humi);
        
        // 先调用key1()更新模式，但不显示
        uint8_t current_mode = key1();
		
		uint8_t temp_threshold = get_temp_threshold();
        uint8_t humi_threshold = get_humi_threshold();
        
        // 调用key2()和key3()处理加减（内部会根据模式自动调整）
        key2();
        key3();
        
        // 显示状态行
        OLED_ShowString(1,1,"mode: ");
        OLED_ShowNum(1,5, current_mode, 1);
        
        // 显示温度和湿度
        OLED_ShowString(2,1,"tem:   C");
        OLED_ShowNum(2,6, temp, 2);
        
        OLED_ShowString(3,1,"hum:   %");
        OLED_ShowNum(3,6, humi, 2);
        
        OLED_ShowString(4,1,"state:");
        
        if(temp >temp_threshold|| humi > humi_threshold){
            turn_on();
            OLED_ShowString(4,7,"on ");
			if(temp >temp_threshold+bgap|| humi > humi_threshold+bgap){
				Motor_SetSpeed(60);
			}else if(temp >temp_threshold+sgap|| humi > humi_threshold+sgap){
				Motor_SetSpeed(40);
			}else {
				Motor_SetSpeed(20);
			}
        }else {
			if(temp <=(temp_threshold-2) && humi <= (humi_threshold-2)){
            turn_off();
			Motor_SetSpeed(0);
            OLED_ShowString(4,7,"off");
			}
		}
        
        // 显示当前阈值
        OLED_ShowString(2, 10, "TT:");
        OLED_ShowNum(2, 13, temp_threshold, 2);
        
        OLED_ShowString(3, 10, "TH:");
        OLED_ShowNum(3, 13, humi_threshold, 2);
        
        Delay_ms(200);  // 适当延时，避免刷新太快
    }
}


