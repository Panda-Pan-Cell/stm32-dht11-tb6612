#include "stm32f10x.h"
#include "delay.h"
#include "oled.h"

#define GPIO_KEY1 GPIO_Pin_15
#define GPIO_KEY2 GPIO_Pin_0
#define GPIO_KEY3 GPIO_Pin_10

uint8_t keymode = 0;
uint8_t keytemp = 35, keyhumi = 70;

void key_init(void){
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitTypeDef GPIO_Instructure;
    GPIO_Instructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Instructure.GPIO_Pin = GPIO_KEY1 | GPIO_KEY2 | GPIO_KEY3;
    GPIO_Instructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_Instructure);
}

// 修改：使用静态变量避免重复触发，添加消抖
uint8_t key1state(void){
    static uint8_t key1_lock = 0;
    if(!GPIO_ReadInputDataBit(GPIOB, GPIO_KEY1)){
        if(key1_lock == 0){
            key1_lock = 1;
            Delay_ms(20);  // 消抖
            if(!GPIO_ReadInputDataBit(GPIOB, GPIO_KEY1)){
                return 1;
            }
        }
    }else{
        key1_lock = 0;
    }
    return 0;
}

uint8_t key1(void){
    if(key1state()){
        keymode++;
        if(keymode >= 3) keymode = 0;  // 确保在0-2之间循环
    }
    return keymode;
}

uint8_t key2(void){
    static uint8_t key2_lock = 0;
    uint8_t mode = keymode;  // 使用当前的keymode，不要再调用key1()
    
    if(!GPIO_ReadInputDataBit(GPIOB, GPIO_KEY2)){
        if(key2_lock == 0){
            key2_lock = 1;
            Delay_ms(20);
            if(!GPIO_ReadInputDataBit(GPIOB, GPIO_KEY2)){
                if(mode == 1){
                    keytemp++;
                }else if(mode == 2){
                    keyhumi++;
                }
            }
        }
    }else{
        key2_lock = 0;
    }
    
    if(mode == 1){
        return keytemp;
    }else if(mode == 2){
        return keyhumi;
    }else return 0;
}

uint8_t key3(void){
    static uint8_t key3_lock = 0;
    uint8_t mode = keymode;  // 使用当前的keymode，不要再调用key1()
    
    if(!GPIO_ReadInputDataBit(GPIOB, GPIO_KEY3)){
        if(key3_lock == 0){
            key3_lock = 1;
            Delay_ms(20);
            if(!GPIO_ReadInputDataBit(GPIOB, GPIO_KEY3)){
                if(mode == 1){
                    keytemp--;
                }else if(mode == 2){
                    keyhumi--;
                }
            }
        }
    }else{
        key3_lock = 0;
    }
    
    if(mode == 1){
        return keytemp;
    }else if(mode == 2){
        return keyhumi;
    }else return 0;
}

// 检查是否需要报警
uint8_t alarm_check(uint8_t temp, uint8_t humi){
    // 不管当前模式如何，只要温度超过温度阈值或湿度超过湿度阈值就报警
    if(temp > keytemp || humi > keyhumi){
        return 1;
    }
    return 0;
}

uint8_t get_temp_threshold(void){
    return keytemp;
}

// 关键修改：添加新函数获取湿度阈值
uint8_t get_humi_threshold(void){
    return keyhumi;
}


