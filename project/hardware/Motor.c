#include "stm32f10x.h"                  // Device header
#include "PWM.h"

/**
  * 函    数：直流电机初始化
  * 参    数：无
  * 返 回 值：无
  */
void Motor_Init(void)
{
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE|RCC_APB2Periph_GPIOC, ENABLE);		//开启GPIOC、E的时钟
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);						//将PC7和PC9引脚初始化为推挽输出	
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_14;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE, &GPIO_InitStructure);						//将PE11和PE14引脚初始化为推挽输出
	
	PWM_Init();													//初始化直流电机的底层PWM
}

/**
  * 函    数：直流电机设置速度
  * 参    数：PWM 要设置的速度，范围：-100~100
  * 返 回 值：无
  */
void Motor_SetPWM1(int8_t PWM1)
{
    int16_t temp;
    uint8_t ccr_val = 0;
    
    if(PWM1 >= 0)        	// 正转
    {
        GPIO_SetBits(GPIOC, GPIO_Pin_7);
        temp = 100 - PWM1;
    }
    else if(PWM1 < 0)        // 反转
    {
        GPIO_ResetBits(GPIOC, GPIO_Pin_7);
        temp = -(44*(PWM1+6)/95 - 57);
    }
	// 限幅 0~100
	if(temp < 0) temp = 0;
	if(temp > 100) temp = 100;
	ccr_val = (uint8_t)temp;
	
    PWM_SetCompare1(ccr_val);
}

void Motor_SetPWM2(int8_t PWM2)
{
	int16_t temp;
    uint8_t ccr_val = 0;
    
    if(PWM2 >= 0)        	// 正转
    {
        GPIO_SetBits(GPIOC, GPIO_Pin_9);
        temp = 100 - PWM2;
    }
    else if(PWM2 < 0)        // 反转
    {
        GPIO_ResetBits(GPIOC, GPIO_Pin_9);
        temp = -(46*(PWM2+9)/92 - 55);
    }
	// 限幅 0~100
	if(temp < 0) temp = 0;
	if(temp > 100) temp = 100;
	ccr_val = (uint8_t)temp;
	
    PWM_SetCompare2(ccr_val);
}

void Motor_SetPWM3(int8_t PWM3)
{
	float temp;
    uint8_t ccr_val = 0;
    
    if(PWM3 >= 0)        	// 正转
    {
        GPIO_ResetBits(GPIOE, GPIO_Pin_11);
        temp = 46*(PWM3-6)/95 + 55;
    }
    else if(PWM3 < 0)        // 反转
    {
        GPIO_SetBits(GPIOE, GPIO_Pin_11);
        temp = 100 - (-PWM3);
    }
	// 限幅 0~100
	if(temp < 0) temp = 0;
	if(temp > 100) temp = 100;
	ccr_val = (uint8_t)temp;
	
    PWM_SetCompare3(ccr_val);
}

void Motor_SetPWM4(int8_t PWM4)
{
	float temp;
    uint8_t ccr_val = 0;
    
    if(PWM4 >= 0)        	// 正转
    {
        GPIO_ResetBits(GPIOE, GPIO_Pin_14);
        temp = 46*(PWM4-6)/95 + 55;
    }
    else if(PWM4 < 0)        // 反转
    {
        GPIO_SetBits(GPIOE, GPIO_Pin_14);
        temp = 100 - (-PWM4);
    }
	// 限幅 0~100
	if(temp < 0) temp = 0;
	if(temp > 100) temp = 100;
	ccr_val = (uint8_t)temp;
	
    PWM_SetCompare4(ccr_val);
}
