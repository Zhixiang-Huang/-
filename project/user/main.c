#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "Buzzer.h"
#include "Key.h"
#include "OLED.h"
#include "HC-SR04.h"
#include "Track.h"
#include "Motor.h"
#include "Encoder.h"
#include "Timer.h"
#include "Serial.h"
#include "Control.h"
#include "bsp_irremote.h"


uint16_t distance = 0;
uint8_t X1 ;
uint8_t X2 ;
uint8_t X3 ;
uint8_t X4 ;

float Target[4],Actual[4],Out[4];		//目标值，实际值，输出值
float Kp[4],Ki[4],Kd[4];				//比例系数
float Error0[4],Error1[4],ErrorInt[4];	//当前误差，上一次误差，误差的累加

uint8_t Start_State;
uint16_t Distance_Time = 500;
uint8_t SR04_State;
uint8_t road[10] = {0};
uint8_t Again_State=0;
uint8_t term=0;

extern uint8_t Length,Width;
extern uint8_t road[10];

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);		//系统中断优先级分组
    OLED_Init();            							//初始化显示屏
    OLED_Clear();           							// 清全屏
	Buzzer_Init();										//蜂鸣器初始化
    OLED_ShowString(1, 1, "SR04 Ready");				//显示启动信息
	Buzzer_ON();										//蜂鸣器响一下
    Delay_ms(600);
	Buzzer_OFF();
    SR04_Init();										//初始化超声波模块
	OLED_ShowString(1,1,"distance:");
	Key_Init();
	Serial_Init();
	Track_Init();										//初始化寻迹模块
	Irremote_Init();
	Control_Init();
	Start_State = 1;
	
	
	while(1)
	{
		if(Distance_Time >= 500)
		{
			Distance_Time = 0;
			distance = SR04_GetDistance();
			OLED_ShowNum(1,10,distance,3);
		}
		
		X1 = Read_Track_Pin_X1();
		X2 = Read_Track_Pin_X2();
		X3 = Read_Track_Pin_X3();
		X4 = Read_Track_Pin_X4();
		uint8_t key = Key_GetNum();
		
		//OLED_ShowNum(2,1,Length,1);
		//OLED_ShowNum(2,2,Length,1);
		//OLED_ShowNum(2,3,Length,1);
		//OLED_ShowNum(2,7,Start_State,1);
		//OLED_ShowNum(2,8,key,1);
		//OLED_ShowNum(2,9,Start_State,1);
		
		if(Start_State == 1&&Again_State==0)
		{
			Track_Work();
		Irremote_car();
		SR04_Work();
		}
			
		
		if (key != 0&&Again_State==1)
		{
			term=0;
			Start_State=1;
			 OLED_Clear(); 
			OLED_ShowNum(2,1,road[0],1);
			OLED_ShowNum(2,2,road[1],1);
			OLED_ShowNum(2,3,road[2],1);
			OLED_ShowNum(2,4,road[3],1);
			OLED_ShowNum(2,5,road[4],1);
			OLED_ShowNum(2,6,road[5],1);
			OLED_ShowNum(2,7,road[6],1);
			OLED_ShowNum(2,8,road[7],1);
			OLED_ShowNum(2,9,road[8],1);
			OLED_ShowNum(2,10,road[9],1);
			
		}
		if(Again_State == 1&&Start_State==1)
		{
			OLED_ShowNum(1,1,term,1);
			Track_Work_Again();
		}

			
	}
}

void TIM6_IRQHandler(void)
{
	static uint16_t Count;
	if(TIM_GetITStatus(TIM6,TIM_IT_Update) == SET)
	{
		Key_Tick();
		
		Count++;
		if(Count>=40)
		{
			Count = 0;
			
			//PID算法部分（位置式PID）		实际转速是：Target*pi*R/20.8，其中R是车轮的半径，单位是m/s
				/*			电机1			*/
				Actual[0] = Encoder_Get1();
				
				Error1[0] = Error0[0];
				Error0[0] = Target[0] - Actual[0];
				ErrorInt[0] += Error0[0];
				
				//积分限幅
				if(ErrorInt[0]>500){ErrorInt[0] = 500;}
				if(ErrorInt[0]<-500){ErrorInt[0] = -500;}
				
				Out[0] = Kp[0]*Error0[0] + Ki[0]*ErrorInt[0] + Kd[0]*(Error0[0]-Error1[0]);
				
				if(Out[0]>100){Out[0] = 100;}
				if(Out[0]<-100){Out[0] = -100;}
				
				/*			电机2			*/
				Actual[1] = Encoder_Get2();
				
				Error1[1] = Error0[1];
				Error0[1] = Target[1] - Actual[1];
				ErrorInt[1] += Error0[1];
				
				//积分限幅
				if(ErrorInt[1]>500){ErrorInt[1] = 500;}
				if(ErrorInt[1]<-500){ErrorInt[1] = -500;}
				
				Out[1] = Kp[1]*Error0[1] + Ki[1]*ErrorInt[1] + Kd[1]*(Error0[1]-Error1[1]);
				
				if(Out[1]>100){Out[1] = 100;}
				if(Out[1]<-100){Out[1] = -100;}
				
				/*			电机3			*/
				Actual[2] = Encoder_Get3();
				
				Error1[2] = Error0[2];
				Error0[2] = Target[2] - Actual[2];
				ErrorInt[2] += Error0[2];
				
				//积分限幅
				if(ErrorInt[2]>500){ErrorInt[2] = 500;}
				if(ErrorInt[2]<-500){ErrorInt[2] = -500;}
				
				Out[2] = Kp[2]*Error0[2] + Ki[2]*ErrorInt[2] + Kd[2]*(Error0[2]-Error1[2]);
				
				if(Out[2]>100){Out[2] = 100;}
				if(Out[2]<-100){Out[2] = -100;}
				
				/*			电机4			*/
				Actual[3] = Encoder_Get4();
				
				Error1[3] = Error0[3];
				Error0[3] = Target[3] - Actual[3];
				ErrorInt[3] += Error0[3];
				
				//积分限幅
				if(ErrorInt[3]>500){ErrorInt[3] = 500;}
				if(ErrorInt[3]<-500){ErrorInt[3] = -500;}
				
				Out[3] = Kp[3]*Error0[3] + Ki[3]*ErrorInt[3] + Kd[3]*(Error0[3]-Error1[3]);
				
				if(Out[3]>100){Out[3] = 100;}
				if(Out[3]<-100){Out[3] = -100;}
				
			//手动停止转动，是一种安全的措施
//			if(MotorFlag == 0)
//			{
				Motor_SetPWM1(Out[0]);
				Motor_SetPWM2(Out[1]);
				Motor_SetPWM3(Out[2]);
				Motor_SetPWM4(Out[3]);
//			}
//			else
//			{
//				Motor_SetPWM1(0);
//				Motor_SetPWM2(0);
//				Motor_SetPWM3(0);
//				Motor_SetPWM4(0);
//			}
		}

		Distance_Time++;
		TIM_ClearITPendingBit(TIM6,TIM_IT_Update);
	}
}
