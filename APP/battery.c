/*
		测量电池电量使用 ADC 采集电压间接测量电源电量的方法
		采集 MCU 中的 PA3 引脚
		此文件中的函数使用前需要使用初始化函数
*/

#include "main.h"
#include "bsp.h"

extern 	ADC_HandleTypeDef hadc1;
int 	Battery_ADCValue;
float	Battery_Voltage;


//电池测量初始化
void Battery_Init(void)
{
	HAL_ADCEx_Calibration_Start(&hadc1);
	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1,HAL_MAX_DELAY);
}


//获取电池电压，返回浮点型
float Battery_GetVoltage(void)
{
	Battery_ADCValue = HAL_ADC_GetValue(&hadc1);
	Battery_Voltage = Battery_ADCValue*1000/4095*3.3/1000;
	return Battery_Voltage;
}


//获取电池剩余电量，返回整型，返回值为百分号前的值
int Battery_GetRemaining(void)
{
	float volt;
	volt = Battery_GetVoltage();
	if(volt>3.0 && volt<=3.3)
		return ((float)100-((float)3.3-volt)*(float)10000/(float)3000*(float)60) ;
	else if(volt>=2.5 && volt<=3.0)
		return ((float)40-((float)3.0-volt)*(float)10000/(float)5000*(float)40);
	else
		return 0;
}
