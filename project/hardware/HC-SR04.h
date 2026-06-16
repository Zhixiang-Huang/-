#ifndef __HC_SR04_H
#define __HC_SR04_h
#include "stm32f10x.h"

extern volatile uint16_t Time;

void SR04_Init(void);
void SR04_Start(void);
static void TIM7_Init(void);
uint16_t SR04_GetDistance(void); 		//ÓÐÓÃµÄ
void SR04_Work(void);

#endif
