#include "main.h"

//uint8_t BL_Data[50];
//volatile uint8_t BL_DataFlag=0;
//extern UART_HandleTypeDef huart3;
//extern DMA_HandleTypeDef hdma_usart3_rx;
//extern DMA_HandleTypeDef hdma_usart3_tx;


////HC05初始化
//void HC05_Init(void)
//{
//	HAL_UARTEx_ReceiveToIdle_DMA(&huart3,BL_Data,sizeof(BL_Data));
//	__HAL_DMA_DISABLE_IT(&hdma_usart3_rx,DMA_IT_HT);
//}


////回调函数，定义一次，不需手动调用
//void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
//{
//	if(huart==&huart3)
//	{
//		HAL_UART_Transmit_DMA(&huart3,BL_Data,Size);//数据回环，用于调试
//		BL_DataFlag = 1;
//		
//		HAL_UARTEx_ReceiveToIdle_DMA(&huart3,BL_Data,sizeof(BL_Data));
//		__HAL_DMA_DISABLE_IT(&hdma_usart3_rx,DMA_IT_HT);	
//	}
//}


////判断HC05是否接收到新数据，如果接收到新数据则返回1，未接收到则返回0
//uint8_t HC05_DataIsNew(void)
//{
//	uint8_t temp = BL_DataFlag;
//	BL_DataFlag = 0;
//	return temp;
//}


////获取HC05接收到的数据（首位）
//uint8_t HC05_GetDataChar(void)
//{
//	return BL_Data[0];
//}