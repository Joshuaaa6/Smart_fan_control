#ifndef __MOTOR_H
#define __MOTOR_H

#include "bsp.h"

#define GPIO_AIN_PORT GPIOA
 
#define AIN1 GPIO_PIN_1
#define AIN2 GPIO_PIN_2

void motor_turn(int speed);

#endif