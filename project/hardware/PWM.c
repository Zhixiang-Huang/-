//根据原理图，选择了TIM1、TIM8输出PWM波

#include "stm32f10x.h"                  // Device header

/**
  * 函    数：PWM初始化
  * 参    数：无
  * 返 回 值：无
  */
void PWM_Init(void)
{
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM8, ENABLE);			//开启TIM8的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);			//开启TIM1的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);			//开启GPIOC的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);			//开启GPIOE的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);			//开启GPIOE的时钟
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);							//将PC6&8引脚初始化为复用推挽输出

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9|GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE, &GPIO_InitStructure);							//将PE9&13引脚初始化为复用推挽输出
																	//受外设控制的引脚，均需要配置为复用模式
	/*用于重映射*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_FullRemap_TIM1, ENABLE);
	
	/*配置时钟源*/
	TIM_InternalClockConfig(TIM8);		//选择TIM8为内部时钟，若不调用此函数，TIM默认也为内部时钟
	TIM_InternalClockConfig(TIM1);		//选择TIM1为内部时钟，若不调用此函数，TIM默认也为内部时钟
	
	/*时基单元初始化*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				//定义结构体变量
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;     //时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; //计数器模式，选择向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;                 //计数周期，即ARR的值
	TIM_TimeBaseInitStructure.TIM_Prescaler = 36 - 1;               //预分频器，即PSC的值
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;            //重复计数器，高级定时器才会用到
	TIM_TimeBaseInit(TIM8, &TIM_TimeBaseInitStructure);             //配置TIM8的时基单元
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);             //配置TIM1的时基单元
	
	/*互补输出和死区关断*/
//	TIM_BDTRInitTypeDef TIM_BDTRInitStructure;
//	TIM_BDTRStructInit(&TIM_BDTRInitStructure); 
//	TIM_BDTRInitStructure.TIM_OSSRState = TIM_OSSRState_Enable;
//	TIM_BDTRInitStructure.TIM_OSSIState = TIM_OSSIState_Enable; 
//	TIM_BDTRInitStructure.TIM_DeadTime = 0;
//	TIM_BDTRInitStructure.TIM_Break = TIM_Break_Disable;
//	TIM_BDTRInitStructure.TIM_BreakPolarity = TIM_BreakPolarity_High; 
//	TIM_BDTRInitStructure.TIM_AutomaticOutput = TIM_AutomaticOutput_Disable;
//	TIM_BDTRInitStructure.TIM_LOCKLevel = TIM_LOCKLevel_OFF;

//	TIM_BDTRConfig(TIM1, &TIM_BDTRInitStructure);
//	TIM_BDTRConfig(TIM8, &TIM_BDTRInitStructure);
	
	/*输出比较初始化*/ 
	TIM_OCInitTypeDef TIM_OCInitStructure;							//定义结构体变量
	TIM_OCStructInit(&TIM_OCInitStructure);                         //结构体初始化，若结构体没有完整赋值
	                                                                //则最好执行此函数，给结构体所有成员都赋一个默认值
	                                                                //避免结构体初值不确定的问题
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;               //输出比较模式，选择PWM模式1
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;       //输出极性，选择为高，若选择极性为低，则输出高低电平取反
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;   //输出使能
	TIM_OCInitStructure.TIM_Pulse = 0;								//初始的CCR值
//	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Set;  	//空闲时比较输出状态
	
	TIM_OC1Init(TIM8, &TIM_OCInitStructure);						//配置TIM8的输出比较通道1、3                      
	TIM_OC3Init(TIM8, &TIM_OCInitStructure);
	TIM_OC1Init(TIM1, &TIM_OCInitStructure);						//配置TIM1的输出比较通道1、3                      
	TIM_OC3Init(TIM1, &TIM_OCInitStructure);

	/*TIM使能*/
	TIM_Cmd(TIM8, ENABLE);			//使能TIM8，定时器开始运行
	TIM_Cmd(TIM1, ENABLE);			//使能TIM1，定时器开始运行
	
	TIM_CtrlPWMOutputs(TIM1, ENABLE);
	TIM_CtrlPWMOutputs(TIM8, ENABLE);
}

/**
  * 函    数：PWM设置CCR
  * 参    数：Compare 要写入的CCR的值，范围：0~100
  * 返 回 值：无
  * 注意事项：CCR和ARR共同决定占空比，此函数仅设置CCR的值，并不直接是占空比
  *           占空比Duty = CCR / (ARR + 1)
  */
void PWM_SetCompare1(uint8_t motor1)
{
	TIM_SetCompare1(TIM8, motor1);
}

void PWM_SetCompare2(uint8_t motor2)
{
	TIM_SetCompare3(TIM8, motor2);
}

void PWM_SetCompare3(uint8_t motor3)
{
	TIM_SetCompare1(TIM1, motor3);
}

void PWM_SetCompare4(uint8_t motor4)
{
	TIM_SetCompare3(TIM1, motor4);
}
