#ifndef __TRACK_H
#define __TRACK_H
#include "stm32f10x.h"

uint8_t Read_Track_Pin_X1(void);
uint8_t Read_Track_Pin_X2(void);
uint8_t Read_Track_Pin_X3(void);
uint8_t Read_Track_Pin_X4(void);
void Track_Init(void);
void Track_Work(void);		//ÐèÒªÐ´µÄ
void Track_Work_Again(void);


#endif

