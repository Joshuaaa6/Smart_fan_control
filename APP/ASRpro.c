/*
		语音模块使用 ASR_PRO 语音识别开发板
		使用 MCU 的 USART_1 资源
		占用 STM32F103C8T6 的 PA9 (USART_1_TX) 、 PA10 (UASRT_1_RX) 和 PA11
		连接关系：	
					-------------------------------------------------
					|	STM32	|	PA9		|	PA10	|	PA11	|
					-------------------------------------------------
					|	ASRPRO	|	PB6		|	PB5		|	PA2		|
					-------------------------------------------------
		MCU 的代码部分需要使用 CubeMX 生成 USART_1 的初始化函数，设置为异步模式
		MCU 的代码部分需要使用 CubeMX 生成 PA11 的初始化函数，设置为 GPIO 推挽输出，初始电平为低电平
		调用此文件的函数前，需要使用一次初始化函数 void ASRpro_Init(void)；
		语音库：
					-----------------------------------------
					|	语音		|	MCU接收到的命令字符	|
					-----------------------------------------
					|	天问		|		'1'				|
					-----------------------------------------
					|	（打）开风扇|		'2'				|
					-----------------------------------------
					|	关（闭）风扇|		'3'				|
					-----------------------------------------
					|	一档		|		'4'				|
					-----------------------------------------
					|	二挡		|		'5'				|
					-----------------------------------------
					|	三挡		|		'6'				|
					-----------------------------------------
					|	四档		|		'7'				|
					-----------------------------------------
					|	手动模式	|		'a'				|
					-----------------------------------------
					|	智能模式	|		'b'				|
					-----------------------------------------
					|	语音模式	|		'c'				|
					-----------------------------------------
					|	蓝牙模式	|		'd'				|
					-----------------------------------------
					
*/

#include "main.h"
#include "stm32f1xx_hal_uart.h"
#include <string.h>
#include "bsp.h"

extern UART_HandleTypeDef huart1;
uint8_t ASRpro_Data;
uint8_t ASRpro_CommandState = 0;
char ASRpro_CommandString[10] = {'\0'};
extern uint8_t speed_stage;
uint32_t i = 0;
extern uint8_t mode;		// 模式
extern uint8_t speed_stage; // 范围0-4 风力的挡位

/*-------------------------- 蓝牙串口的-------------------------*/

extern uint8_t rx_data;
extern char rx_buff[50];
extern uint8_t rx_count;
extern uint32_t rx_time;
extern uint32_t rx_clear_time;

// 语音模块初始化
void ASRpro_Init(void)
{

	HAL_UART_Receive_IT(&huart1, &ASRpro_Data, 1);
}

// 接收完成的回调函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart == &huart1)
	{
		switch (ASRpro_Data)//语音控制切换模式
		{
		case 'a':
			mode = 0, speed_stage = 0;
			break;
		case 'b':
			mode = 1, speed_stage = 0;
			break;
		case 'c':
			mode = 2, speed_stage = 0;
			break;
		case 'd':
			mode = 3, speed_stage = 0;
		case 'e':
			mode = 4, speed_stage = 0;
			break;
		}
		if (mode == 2)//模式3语音控制
		{
			ASRpro_EnableControlFan();
			switch (ASRpro_Data)
			{

			case '2':
				speed_stage = 1;
				break;
			case '3':
				speed_stage = 0;
				break;
			case '4':
				speed_stage = 1;
				break;
			case '5':
				speed_stage = 2;
				break;
			case '6':
				speed_stage = 3;
				break;
			case '7':
				speed_stage = 4;
				break;
			}
		}
		else
		{
			ASRpro_DisableControlFan();
		}

		HAL_UART_Receive_IT(&huart1, &ASRpro_Data, 1);
	}

	if (huart == &huart3)//处理蓝牙接收到的数据
	{

		rx_buff[rx_count++] = rx_data;
		HAL_UART_Receive_IT(&huart3, (uint8_t *)&rx_data, 1);
	}
}

// 语音模块处理函数
/*void ASRpro_Handler(UART_HandleTypeDef *huart) {
	if (huart->Instance != USART1) return;

	switch(ASRpro_Data)
	{
		case 'a' : mode = 0 ,speed_stage = 0;break;
		case 'b' : mode = 1,speed_stage = 0;break;
		case 'c' : mode = 2,speed_stage = 0;break;
		case 'd' : mode = 3,speed_stage = 0;break;
	}
	if( mode  == 2)
	{
		ASRpro_EnableControlFan();
		switch (ASRpro_Data)
	{

		case '2':speed_stage = 1;break;
		case '3':speed_stage = 0;break;
		case '4':speed_stage = 1;break;
		case '5':speed_stage = 2;break;
		case '6':speed_stage = 3;break;
		case '7':speed_stage = 4;break;
	}
  }
	else
	{
		ASRpro_DisableControlFan();
	}

	HAL_UART_Receive_IT(&huart1,&ASRpro_Data,1);
}
*/
// 获取语音模块的命令状态，接收到命令时返回1
uint8_t ASRpro_GetCommandState(void)
{
	uint8_t temp = ASRpro_CommandState;
	ASRpro_CommandState = 0;
	return temp;
}

// 获取语音模块的命令，返回单字符类型的命令
uint8_t ASRpro_GetCommand(void)
{
	return ASRpro_Data;
}

// 获取语音模块的命令字符串，直接返回字符串类型的命令
char *ASRpro_GetCommandString(void)
{
	strcpy(ASRpro_CommandString, "          ");
	switch (ASRpro_Data)
	{
	case '1':
		strcpy(ASRpro_CommandString, "wake up");
		break;
	case '2':
		strcpy(ASRpro_CommandString, "trun on");
		break;
	case '3':
		strcpy(ASRpro_CommandString, "turn off");
		break;
	case '4':
		strcpy(ASRpro_CommandString, "speed 1");
		break;
	case '5':
		strcpy(ASRpro_CommandString, "speed 2");
		break;
	case '6':
		strcpy(ASRpro_CommandString, "speed 3");
		break;
	case '7':
		strcpy(ASRpro_CommandString, "speed 4");
		break;
	}
	return ASRpro_CommandString;
}

void ASRpro_EnableControlFan(void)
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
}

// 当处于非语音模式时，需要用此函数禁止语音模块对风扇的控制
void ASRpro_DisableControlFan(void)
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
}
