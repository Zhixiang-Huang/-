#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "Control.h"
#include "track.h"

// 全局变量，记录 ECHO 高电平持续时间（单位：微秒，假设定时器计数频率 1MHz）
volatile uint16_t Time;
extern uint16_t distance;

extern uint8_t X1 ;
extern uint8_t X2 ;
extern uint8_t X3 ;
extern uint8_t X4 ;

extern uint8_t SR04_State;
extern uint8_t Width,Length;
extern uint8_t term;
extern uint8_t road[10];

// 本地函数声明
static void TIM7_Init(void);


void EXTI15_10_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line12) != RESET)
    {
       if (GPIO_ReadInputDataBit(GPIOF, GPIO_Pin_12) == SET)  // 上升沿
       {
//            // 清零计数器，开始计时
            TIM_SetCounter(TIM7, 0);
           TIM_Cmd(TIM7, ENABLE);
       }
        else  // 下降沿
       {
//            // 停止计时，读取计数值
            TIM_Cmd(TIM7, DISABLE);
            Time = TIM_GetCounter(TIM7);
        }
        EXTI_ClearITPendingBit(EXTI_Line12);
    }
}

// 定时器7初始化：计数频率 1MHz，每 1us 计数一次

static void TIM7_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7, ENABLE);
    
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    // 预分频器：72-1，得到 72MHz/72 = 1MHz
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period = 0xFFFF;          // 最大计数值
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM7, &TIM_TimeBaseStructure);
    
    TIM_Cmd(TIM7, DISABLE);   // 初始不使能，由上升沿开启
}

void SR04_Init(void)
{
    // 1. 开启 GPIOF 和 AFIO 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOF | RCC_APB2Periph_AFIO, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 2. TRIG 输出 (PF11)
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOF, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOF, GPIO_Pin_11);   // TRIG 初始低电平
    
    // 3. ECHO 输入 (PF12)
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;   // 下拉输入
    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_12;
    GPIO_Init(GPIOF, &GPIO_InitStructure);
    
    // 4. 将 PF12 映射到 EXTI 线 12
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOF, GPIO_PinSource12);
    
    // 5. 配置 EXTI 线 12：上升沿和下降沿触发
    EXTI_InitTypeDef EXTI_InitStructure;
    EXTI_InitStructure.EXTI_Line = EXTI_Line12;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
    
    // 6. 配置 NVIC 中断优先级 (PF12 属于 EXTI15_10 中断线)
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
	
	// 7. 初始化定时器7
	 TIM7_Init();
}


void SR04_Start(void)
{
    // 发送 ≥10us 的高电平脉冲
    GPIO_SetBits(GPIOF, GPIO_Pin_11);
    Delay_us(45);                       // 45us 足够
    GPIO_ResetBits(GPIOF, GPIO_Pin_11); // 
    
    Time = 0;   // 清零全局时间
    // 定时器不在此时使能，等待上升沿到来后再使能
}

uint16_t SR04_GetDistance(void)
{
    SR04_Start();
    uint32_t timeout = 30000;   // 约 30ms 超时
    while (Time == 0 && timeout--)
    {
        Delay_us(1);
    }
    if (Time == 0) return 0;
    // 可选：限制最大距离（例如超过 400cm 返回 0）
    if (Time > 23500) return 0;  // 23500us ≈ 400cm
    return (uint16_t)((Time * 0.034f) / 2.0f);
}

// 启动一次测距：发送触发脉冲

void SR04_Work(void)
{
	if(distance <= 30 && distance >= 5)
	{
		Control_Back();			//后退
		term--;
		road[term]=0;
		
		
		while( !( (X2==0)&&(X1==0)&&(X3==0)&&(X4==0) ) )
		{
			X1 = Read_Track_Pin_X1();
			X2 = Read_Track_Pin_X2();
			X3 = Read_Track_Pin_X3();
			X4 = Read_Track_Pin_X4();
		}
		
		Control_Stop();
		Delay_ms(1000);
		if(Length>=Width)
		{
			SR04_State = 1;
			Length++;
		}
		else if(Width>Length)
		{
			SR04_State = 2;
			Width++;
		}
	}
}
