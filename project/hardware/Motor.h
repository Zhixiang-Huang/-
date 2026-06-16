#ifndef __MOTOR_H
#define __MOTOR_H

void Motor_Init(void);
void Motor_SetPWM1(int8_t PWM1);		//左前电机，-100 <= PWM1 <= 100
void Motor_SetPWM2(int8_t PWM2);		//左后电机，-100 <= PWM2 <= 100
void Motor_SetPWM3(int8_t PWM3);		//右前电机，-100 <= PWM3 <= 100
void Motor_SetPWM4(int8_t PWM4);		//右后电机，-100 <= PWM4 <= 100

#endif
