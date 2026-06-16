#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "Encoder.h"
#include "Timer.h"
#include "Control.h"
#include "Delay.h"

extern float Target[4],Actual[4],Out[4];		//目标值，实际值，输出值
extern float Kp[4],Ki[4],Kd[4];							//比例系数
extern float Error0[4],Error1[4],ErrorInt[4];	//当前误差，上一次误差，误差的累加

/*	初始化	*/
void Control_Init(void)
{	
	Kp[0] = 0.18;Kp[1] = 0.18;Kp[2] = 0.37;Kp[3] = 0.37;
	Ki[0] = 0.18;Ki[1] = 0.18;Ki[2] = 0.14;Ki[3] = 0.14;
	Kd[0] = 0.00;Kd[0] = 0.00;Kd[2] = 0.01;Kd[3] = 0.00;
	
	Motor_Init();
	Encoder_Init();
	Timer_Init();
}

/*	停止	*/
void Control_Stop(void)
{
	Target[0] = 0;
	Target[1] = 0;
	Target[2] = 0;
	Target[3] = 0;
}

/*	前进	*/
void Control_Go(void)
{
	Target[0] = 130;
	Target[1] = 130;
	Target[2] = 130;
	Target[3] = 130;
}
	

/*	后退	*/
void Control_Back(void)
{
	Target[0] = -70;
	Target[1] = -70;
	Target[2] = -70;
	Target[3] = -70;
}

/*	左转	*/
void Control_TurnLeft(uint8_t k)
{
	if(k == 1)
	{
		Target[0] = 0;
		Target[1] = 0;
		Target[2] = 130;
		Target[3] = 130;
	}
	else if(k == 2)
	{
		Target[0] = 180;
		Target[1] = 180;
		Target[2] = 0;
		Target[3] = 0;
	}
}

/*	右转	*/
void Control_TurnRight(uint8_t k)
{
	if(k == 1)
	{
			Target[0] = 130;
			Target[1] = 130;
			Target[2] = 0;
			Target[3] = 0;
	}
	else if(k == 2)
	{
		Target[0] = 180;
		Target[1] = 180;
		Target[2] = 0;
		Target[3] = 0;
	}
}

/*	原地左转	*/
void Control_TurnLeft_InPlace(void)
{
	Target[0] = -80;
	Target[1] = -80;
	Target[2] = 130;
	Target[3] = 130;
	
	Delay_ms(584);
}

/*	原地右转	*/
void Control_TurnRight_InPlace(void)
{
	Target[0] = 130;
	Target[1] = 130;
	Target[2] = -80;
	Target[3] = -80;
	Delay_ms(584);
}
