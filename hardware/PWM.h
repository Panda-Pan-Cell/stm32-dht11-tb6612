#ifndef __PWM_H
#define __PWM_H

void PWM_Init(void);
void PWM_SetCompare1(uint16_t Compare);
void Set_HeaterPower(uint8_t power);
int16_t PID_Compute(short setpoint, short measured);

#endif
