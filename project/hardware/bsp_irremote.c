#include "stm32f10x.h"                  // Device header
#include "Serial.h"
#include "Buzzer.h"
#include "bsp_irremote.h"
#include "Control.h"

// 全局变量定义
uint8_t g_hwjs_DATA     = CLR_CLR;
uint8_t g_hwjs_DATA_old = CLR_CLR;
uint8_t g_data_deal     = CLR_CLR;
uint16_t g_car_time     = 0;

uint8_t beep_state  = 0;

extern uint8_t Start_State;

/**
 * @brief  红外模块 + 外部中断初始化(标准库)
 */
void Irremote_Init(void)
{
    GPIO_InitTypeDef        GPIO_InitStruct;
    EXTI_InitTypeDef        EXTI_InitStruct;
    NVIC_InitTypeDef        NVIC_InitStruct;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOG | RCC_APB2Periph_AFIO, ENABLE);

    GPIO_InitStruct.GPIO_Pin   = Irremote_GPIO_PIN;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_Init(Irremote_GPIO_PORT, &GPIO_InitStruct);

    GPIO_EXTILineConfig(Irremote_EXTI_PORT, Irremote_EXTI_PIN);

    EXTI_InitStruct.EXTI_Line    = Irremote_EXTI_LINE;
    EXTI_InitStruct.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStruct.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel         = Irremote_EXTI_IRQ;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority        = 3;
    NVIC_InitStruct.NVIC_IRQChannelCmd      = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
}

/**
 * @brief  采集低电平持续时间
 */
uint16_t InfraredRecvLowTime(void)
{
    uint16_t time = 0;
    while (GPIO_ReadInputDataBit(Irremote_GPIO_PORT, Irremote_GPIO_PIN) == 0)
    {
        if (time >= 500) break;
        time++;
        Delay_us(17);
    }
    return time;
}

/**
 * @brief  采集高电平持续时间
 */
uint16_t InfraredRecvHighTime(void)
{
    uint16_t time = 0;
    while (GPIO_ReadInputDataBit(Irremote_GPIO_PORT, Irremote_GPIO_PIN) == 1)
    {
        if (time >= 250) break;
        time++;
        Delay_us(17);
    }
    return time;
}

/**
 * @brief  NEC协议红外数据解析
 * @retval 按键码 / Irremote_error 错误
 */
uint8_t InfraredDataRecv(void)
{
    uint16_t time;
    uint8_t i, j;
    uint8_t data[4] = {0};

    time = InfraredRecvLowTime();
    if (time < 400 || time >= 500)
        return Irremote_error;

    time = InfraredRecvHighTime();
    if (time < 150 || time > 250)
        return Irremote_error;

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 8; j++)
        {
            time = InfraredRecvLowTime();
            if (time < 20 || time > 35)
                return Irremote_error;

            time = InfraredRecvHighTime();
            data[i] <<= 1;
            if (time >= 35)
                data[i] |= 0x01;
        }
    }
    return data[2];
}

/**
 * @brief  打印红外按键值
 */
void Print_Irremote(void)
{	
    if (g_hwjs_DATA != CLR_CLR)
    {
        Serial_Printf("irrmote key is :%X \r\n", g_hwjs_DATA);
        g_hwjs_DATA = CLR_CLR;
    }
}

/**
 * @brief  红外按键业务逻辑
 * 调速逻辑：控制比例系数k，范围 1.0 ~ 3.0，步进 ±1
 */
void Irremote_car(void)
{
    if (g_hwjs_DATA != CLR_CLR)
    {
        g_data_deal = g_hwjs_DATA;
        g_hwjs_DATA = CLR_CLR;
    }

    switch (g_data_deal)
    {
        // 前进：固定基础转速 Target0
        case IR_UP:
            g_car_time = 300;
            Control_Go();
            g_data_deal = g_hwjs_DATA_old;
            break;

        // 后退
        case IR_DOWN:
            g_car_time = 300;
            Control_Back();
            g_data_deal = g_hwjs_DATA_old;
            break;
		
        // 原地左旋
        case IR_LEFT_SPIN:
            g_car_time = 300;
            Control_TurnLeft_InPlace();
            g_data_deal = g_hwjs_DATA_old;
            break;

        // 原地右旋
        case IR_RIHGT_SPIN:
            g_car_time = 300;
            Control_TurnRight_InPlace();
            g_data_deal = g_hwjs_DATA_old;
            break;

        // 总关闭：停机
        case IR_POWER:
			Control_Stop();
			if(Start_State == 0)
				Start_State = 1;
			if(Start_State == 1)
				Start_State = 0;
            g_data_deal = g_hwjs_DATA_old;
            break;

        default:
            break;
    }
}
