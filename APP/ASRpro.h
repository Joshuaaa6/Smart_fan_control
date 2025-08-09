#ifndef __ASRPRO_H__
#define __ASRPRO_H__

void 	ASRpro_Init(void);
void ASRpro_Handler(UART_HandleTypeDef *huart);
uint8_t ASRpro_GetCommandState(void);
uint8_t ASRpro_GetCommand(void);
char* 	ASRpro_GetCommandString(void);
void ASRpro_EnableControlFan(void);
void ASRpro_DisableControlFan(void);

#endif 
