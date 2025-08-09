#include "key.h"

/*
@brief:获取按键值
@return : 按键值
*/
uint8_t key_scan(void)
{
	uint8_t temp = 0;
	if(HAL_GPIO_ReadPin(GPIO_PORT,key_reduce) == 0) temp =1;
	if(HAL_GPIO_ReadPin(GPIO_PORT,key_add) == 0) temp =2;
	
	return temp;
}
	
	