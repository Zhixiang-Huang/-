#include "stm32f10x.h"                  // Device header
#include "Control.h"
#include "Delay.h"


extern uint16_t Way[4];

extern uint8_t X1 ;
extern uint8_t X2 ;
extern uint8_t X3 ;
extern uint8_t X4 ;

extern uint8_t Start_State;
extern uint8_t SR04_State;
extern uint8_t Again_State;
extern uint8_t road[10];
extern uint8_t term;

uint8_t Width = 5,Length = 5;

void Track_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOF| RCC_APB2Periph_GPIOG, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14| GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOF, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;   
	GPIO_Init(GPIOG, &GPIO_InitStructure);
}

uint8_t Read_Track_Pin_X1()
{
	uint8_t X1;
	X1=GPIO_ReadInputDataBit(GPIOF, GPIO_Pin_13);
	return X1;
}

uint8_t Read_Track_Pin_X2()
{
	uint8_t X2;
	X2=GPIO_ReadInputDataBit(GPIOF, GPIO_Pin_14);
	return X2;
}

uint8_t Read_Track_Pin_X3()
{
	uint8_t X3;
	X3=GPIO_ReadInputDataBit(GPIOF, GPIO_Pin_15);
	return X3;
}

uint8_t Read_Track_Pin_X4()
{
	uint8_t X4;
	X4=GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_0);
	return X4;
}

void Track_Work()															//第一遍寻迹
{
	if(((X2==0)&&(X1==0)&&(X3==0)&&(X4==0)) && 
			(
			((Length>=Width)&&(SR04_State==0)) || SR04_State == 3 || SR04_State == 5
			))    //ֱ在十字路口左转
	{
		
		if((Length>=Width)&&(SR04_State==0))
		{
			Control_TurnLeft_InPlace();			
			road[term]=1;
			
			
		}
		else if(SR04_State == 1)
		{
			Control_Go();
			Delay_ms(50);
			Control_TurnLeft_InPlace();
			road[term]=1;
			
			SR04_State = 4;
		}
		else if(SR04_State == 3)
		{
			Control_TurnLeft_InPlace();
			road[term]=1;
			
			SR04_State  = 6;
		}
		else if(SR04_State == 5)
		{
			Delay_ms(60);
			if(Length == Width+1)
			{
				SR04_State = 0;
				
			}
		}
		Length--;
		term++;
	}
	else if(((X2==0)&&(X1==0)&&(X3==0)&&(X4==0)) && 
			(
			((Width>Length)&&(SR04_State==0)) ||  SR04_State == 4 || SR04_State == 6
			))    //ֱ在十字路口右转
	{
		if((Width>Length)&&(SR04_State==0))
		{
			Control_TurnRight_InPlace();
			road[term]=2;
			
		}
		else if(SR04_State == 2)
		{
			Control_Go();
			Delay_ms(50);
			Control_TurnRight_InPlace();	
			road[term]=2;
			
			SR04_State = 3;
		}
		else if(SR04_State == 4)
		{
			Control_TurnRight_InPlace();
			road[term]=2;
			
			SR04_State  = 5;
		}
		else if(SR04_State == 6)
		{
			Delay_ms(60);
			if(Width == Length+2)
			{
				SR04_State = 0;
			}
		}
		Width--;
		term++;
	}
	else if(((X2==0)&&(X1==0)&&(X3==0)&&(X4==0)) && 
			(
			((Length>=Width)&&(SR04_State==0)) || SR04_State == 1 
	))    //ֱ变种在十字路口左转，不将遇到障碍之后的调整动作计入决策数组
	{
		
		if((Length>=Width)&&(SR04_State==0))
		{
			Control_TurnLeft_InPlace();			
			
			
			
		}
		else if(SR04_State == 1)
		{
			Control_Go();
			Delay_ms(50);
			Control_TurnLeft_InPlace();
			
			
			SR04_State = 4;
		}
		else if(SR04_State == 3)
		{
			Control_TurnLeft_InPlace();
			
			
			SR04_State  = 6;
		}
		else if(SR04_State == 5)
		{
			Delay_ms(60);
			if(Length == Width+1)
			{
				SR04_State = 0;
				
			}
		}
		Length--;
		term++;
	}
	else if(((X2==0)&&(X1==0)&&(X3==0)&&(X4==0)) && 
			(
			((Width>Length)&&(SR04_State==0)) || SR04_State == 2 
			))    //ֱ同理，变种的在十字路口右转
	{
		if((Width>Length)&&(SR04_State==0))
		{
			Control_TurnRight_InPlace();
			
			
		}
		else if(SR04_State == 2)
		{
			Control_Go();
			Delay_ms(50);
			Control_TurnRight_InPlace();	
			
			
			SR04_State = 3;
		}
		else if(SR04_State == 4)
		{
			Control_TurnRight_InPlace();
			
			
			SR04_State  = 5;
		}
		else if(SR04_State == 6)
		{
			Delay_ms(60);
			if(Width == Length+2)
			{
				SR04_State = 0;
			}
		}
		Width--;
		term++;
	}
	
	
	if((X1==1)&&(X3==0))    //向右微调
	{
		Control_TurnRight(1);
	}
	else if((X1==0)&&(X3==1))    //向左微调
	{
		
		Control_TurnLeft(1);
	}
	else if((X2==1)&&(X1==1)&&(X3==1)&&(X4==0))    //向右大调
	{
		
		Control_TurnRight(2);
	}
	else if((X2==0)&&(X1==0)&&(X3==0)&&(X4==1))    //向左大调
	{
		
		Control_TurnLeft(2);
	}
	else if((X1==0)&&(X3==0))  	//ֱ直行
	{
		Control_Go();
	}
	
	if(Length == 0 && Width == 0)
	{
		Delay_ms(400);
		Start_State = 0;
		Control_Stop();		
		Again_State = 1;
	}
}

void Track_Work_Again()														//每个路口  1为左转 2为右转 0为直行
																												//road 数组记录的10个路口的左右转情况
{
	 X1 = Read_Track_Pin_X1();
    X2 = Read_Track_Pin_X2();
    X3 = Read_Track_Pin_X3();
    X4 = Read_Track_Pin_X4();
	
	if(term!=10)
	{
		if ((X2==0)&&(X1==0)&&(X3==0)&&(X4==0))     // 检测到路口
{
    if (road[term] == 1) {
        Control_TurnLeft_InPlace();
    } else if (road[term] == 2) {
        Control_TurnRight_InPlace();
    } else if (road[term] == 0) {
        Control_Go();        // 直行
    }
    term++;   // 记录已处理此路口

    // 等待小车离开路口（传感器不再全黑）
    while (1) {
        uint8_t X1_new = Read_Track_Pin_X1();
        uint8_t X2_new = Read_Track_Pin_X2();
        uint8_t X3_new = Read_Track_Pin_X3();
        uint8_t X4_new = Read_Track_Pin_X4();
        if (!(X2_new==0 && X1_new==0 && X3_new==0 && X4_new==0))
            break;   // 离开路口
        Delay_ms(10);
    }
    return;   // 重要：退出函数，避免本次循环继续执行后面的循迹调整
}
	if((X1==1)&&(X3==0))    //向右微调
	{
		Control_TurnRight(1);
	}
	else if((X1==0)&&(X3==1))    //向左微调
	{
		
		Control_TurnLeft(1);
	}
	else if((X2==1)&&(X1==1)&&(X3==1)&&(X4==0))    //向右大调
	{
		
		Control_TurnRight(2);
	}
	else if((X2==0)&&(X1==0)&&(X3==0)&&(X4==1))    //向左大调
	{
		
		Control_TurnLeft(2);
	}
	else if((X1==0)&&(X3==0))  	//ֱ直行
	{
		Control_Go();
	}
	
	}
	else if(term >=10)
	{
		Control_Go();
		Delay_ms(400);
		Control_Stop();
		Again_State=0;
		Start_State=0;
	}

	
	
}
