#include "stm32f10x.h"                  // Device header

void Buzzer_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOG,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOG, &GPIO_InitStructure);
	
	GPIO_SetBits(GPIOG, GPIO_Pin_12);
	
	
}

void Buzzer_ON(void)
{
	GPIO_SetBits(GPIOG,GPIO_Pin_12);
}

void Buzzer_OFF(void)
{
	GPIO_ResetBits(GPIOG,GPIO_Pin_12);
}
void Buzzer_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOG, GPIO_Pin_12) == 0)
	{
		GPIO_SetBits(GPIOG, GPIO_Pin_12);
	}
	else
	{
		GPIO_ResetBits(GPIOG, GPIO_Pin_12);
	}
	
}

