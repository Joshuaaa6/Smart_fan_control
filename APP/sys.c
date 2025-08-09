#include "stm32f1xx_hal.h"

/**
  * @brief  执行 WFI 指令，进入低功耗模式
  * @retval 无
  */
void WFI_SET(void)
{
    __WFI(); // 使用 CMSIS 提供的 WFI 宏
}

/**
  * @brief  关闭所有中断 (设置 PRIMASK 寄存器)
  * @retval 无
  */
void INTX_DISABLE(void)
{
    __disable_irq(); // 使用 CMSIS 提供的禁用中断宏
}

/**
  * @brief  开启所有中断 (清除 PRIMASK 寄存器)
  * @retval 无
  */
void INTX_ENABLE(void)
{
    __enable_irq(); // 使用 CMSIS 提供的启用中断宏
}

/**
  * @brief  设置主堆栈指针 (MSP)
  * @param  addr: 栈顶地址
  * @retval 无
  */
void MSR_MSP(uint32_t addr)
{
    __set_MSP(addr); // 使用 CMSIS 提供的设置 MSP 宏
}