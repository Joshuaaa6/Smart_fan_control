#ifndef __SYS_H
#define __SYS_H

#include "stm32f1xx_hal.h"

/* IO口操作宏定义 */

// 使用 HAL 库的 GPIO 操作替代位带操作
#define PAout(n)   HAL_GPIO_WritePin(GPIOA, (1 << n), GPIO_PIN_SET)  // 输出高电平
#define PAin(n)    HAL_GPIO_ReadPin(GPIOA, (1 << n))                 // 输入状态

#define PBout(n)   HAL_GPIO_WritePin(GPIOB, (1 << n), GPIO_PIN_SET)  // 输出高电平
#define PBin(n)    HAL_GPIO_ReadPin(GPIOB, (1 << n))                 // 输入状态

#define PCout(n)   HAL_GPIO_WritePin(GPIOC, (1 << n), GPIO_PIN_SET)  // 输出高电平
#define PCin(n)    HAL_GPIO_ReadPin(GPIOC, (1 << n))                 // 输入状态

#define PDout(n)   HAL_GPIO_WritePin(GPIOD, (1 << n), GPIO_PIN_SET)  // 输出高电平
#define PDin(n)    HAL_GPIO_ReadPin(GPIOD, (1 << n))                 // 输入状态

#define PEout(n)   HAL_GPIO_WritePin(GPIOE, (1 << n), GPIO_PIN_SET)  // 输出高电平
#define PEin(n)    HAL_GPIO_ReadPin(GPIOE, (1 << n))                 // 输入状态

#define PFout(n)   HAL_GPIO_WritePin(GPIOF, (1 << n), GPIO_PIN_SET)  // 输出高电平
#define PFin(n)    HAL_GPIO_ReadPin(GPIOF, (1 << n))                 // 输入状态

#define PGout(n)   HAL_GPIO_WritePin(GPIOG, (1 << n), GPIO_PIN_SET)  // 输出高电平
#define PGin(n)    HAL_GPIO_ReadPin(GPIOG, (1 << n))                 // 输入状态

/* 以下为汇编函数的 HAL 替代实现 */

// 执行 WFI 指令，进入低功耗模式
static inline void WFI_SET(void)
{
    __WFI(); // 使用 CMSIS 提供的 WFI 宏
}

// 关闭所有中断 (设置 PRIMASK 寄存器)
static inline void INTX_DISABLE(void)
{
    __disable_irq(); // 使用 CMSIS 提供的禁用中断宏
}

// 开启所有中断 (清除 PRIMASK 寄存器)
static inline void INTX_ENABLE(void)
{
    __enable_irq(); // 使用 CMSIS 提供的启用中断宏
}

// 设置主堆栈指针 (MSP)
static inline void MSR_MSP(uint32_t addr)
{
    __set_MSP(addr); // 使用 CMSIS 提供的设置 MSP 宏
}

#endif