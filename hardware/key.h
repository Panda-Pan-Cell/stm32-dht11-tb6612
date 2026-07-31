#ifndef __KEY_H
#define __KEY_H

void key_init(void);
uint8_t key1state(void);
uint8_t key1(void);
int16_t key2(void);
int16_t key3(void);
int16_t num(void);
uint8_t alarm_check(uint8_t temp, uint8_t humi);
int16_t get_temp_threshold(void);  
int16_t get_humi_threshold(void); 

#endif
