#ifndef __BSP_IRREMOTE_H__
#define __BSP_IRREMOTE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f10x.h"
#include "delay.h"
#include "Serial.h"   // 串口打印
#include "buzzer.h"   // 蜂鸣器

// 红外错误码 & 清空标记
#define Irremote_error   	0x01
#define CLR_CLR       		0xFF

// 红外按键定义（移除 IR_1/IR_2/IR_LIGHT 无用按键宏）
#define IR_POWER			0x00
#define IR_UP				0x80
#define IR_LEFT				0x20
#define IR_BEEP				0xA0
#define IR_RIGHT			0x60
#define IR_LEFT_SPIN	 	0x10
#define IR_DOWN		   		0x90
#define IR_RIHGT_SPIN		0x50
#define IR_ADD				0x30
#define IR_0				0xB0
#define IR_SUB				0x70

// 红外引脚配置 PG11
#define Irremote_GPIO_PORT  GPIOG
#define Irremote_GPIO_PIN   GPIO_Pin_11
#define Irremote_EXTI_PORT  GPIO_PortSourceGPIOG
#define Irremote_EXTI_PIN   GPIO_PinSource11
#define Irremote_EXTI_LINE  EXTI_Line11
#define Irremote_EXTI_IRQ   EXTI15_10_IRQn

// 全局变量声明
extern uint8_t g_hwjs_DATA;
extern uint8_t g_hwjs_DATA_old;
extern uint8_t g_data_deal;
extern uint16_t g_ircar_speed;
extern uint16_t g_car_time;
extern uint8_t beep_state;

// 函数声明
void Irremote_Init(void);
uint8_t InfraredDataRecv(void);		//给stm32f10x_it.c调用的
void Print_Irremote(void);			//调试用的，本工程的红外遥控模块已调试完毕
void Irremote_car(void);			//遥控的工作逻辑，需要在while调用（类似循迹模块的Track_Work函数）

#ifdef __cplusplus
}
#endif

#endif
