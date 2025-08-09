#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f1xx_hal.h"
#include "bsp.h"
void DHT11_Init(void);
uint8_t DHT11_ReadData(float *temperature, float *humidity);

#endif