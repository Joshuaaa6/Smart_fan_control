#include "motor.h"



/*
@brief:电机转动函数
@param:速度 范围-100-100
*/

void motor_turn(int speed)
{
	if(speed > 0&& speed <=100)//电机正转
	{	
	HAL_GPIO_WritePin(GPIO_AIN_PORT,AIN2,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIO_AIN_PORT,AIN1,GPIO_PIN_SET);
	__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_1,speed);
	}
	 else if (speed < 0 && speed >=-100)//电机反转
	{
		speed = -speed;
		HAL_GPIO_WritePin(GPIO_AIN_PORT,AIN2,GPIO_PIN_SET);
	  HAL_GPIO_WritePin(GPIO_AIN_PORT,AIN1,GPIO_PIN_RESET);
 	__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_1,speed);
	}
	else
	{
		__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_1,0);
	}
	
}
