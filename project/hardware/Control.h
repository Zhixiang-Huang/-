#ifndef __CONTROL_H__
#define __CONTROL_H__

extern float Target[4];

void Control_Init(void);
void Control_Go(void);						//直行
void Control_Back(void);					//后退
void Control_TurnLeft(uint8_t k);			//左转，可以通过k来选择挡位，一般建议写好的挡位不要改，通过改函数中的数字来调试
void Control_TurnRight(uint8_t k);			//右转，同上
void Control_TurnLeft_InPlace(void);		//原地左转
void Control_TurnRight_InPlace(void);		//原地右转
void Control_Stop(void);					//停车

#endif
