#ifndef __KEY_H
#define __KEY_H

#include "bsp.h"

#define GPIO_PORT GPIOB
#define key_add GPIO_PIN_0
#define key_reduce GPIO_PIN_1


uint8_t key_scan(void);


#endif