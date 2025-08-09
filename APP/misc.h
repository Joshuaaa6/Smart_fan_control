#ifndef __MISC_HAL_H
#define __MISC_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Exported Types ------------------------------------------------------------*/

/**
  * @brief  NVIC Init Structure definition
  */
typedef struct
{
    IRQn_Type IRQChannel;                     /*!< Specifies the IRQ channel to be enabled or disabled.
                                                   This parameter can be a value of @ref IRQn_Type */

    uint32_t PreemptionPriority;              /*!< Specifies the pre-emption priority for the IRQ channel.
                                                   This parameter can be a value between 0 and 15. */

    uint32_t SubPriority;                     /*!< Specifies the subpriority level for the IRQ channel.
                                                   This parameter can be a value between 0 and 15. */

    FunctionalState IRQChannelCmd;            /*!< Specifies whether the IRQ channel defined in IRQChannel
                                                   will be enabled or disabled.
                                                   This parameter can be set either to ENABLE or DISABLE */
} NVIC_InitTypeDef_HAL;

/* Exported Constants --------------------------------------------------------*/

/* NVIC Priority Grouping */
#define NVIC_PRIORITYGROUP_0         NVIC_PRIORITYGROUP_0 /*!< 0 bits for pre-emption priority, 4 bits for subpriority */
#define NVIC_PRIORITYGROUP_1         NVIC_PRIORITYGROUP_1 /*!< 1 bits for pre-emption priority, 3 bits for subpriority */
#define NVIC_PRIORITYGROUP_2         NVIC_PRIORITYGROUP_2 /*!< 2 bits for pre-emption priority, 2 bits for subpriority */
#define NVIC_PRIORITYGROUP_3         NVIC_PRIORITYGROUP_3 /*!< 3 bits for pre-emption priority, 1 bits for subpriority */
#define NVIC_PRIORITYGROUP_4         NVIC_PRIORITYGROUP_4 /*!< 4 bits for pre-emption priority, 0 bits for subpriority */

/* Exported Macros -----------------------------------------------------------*/

/* Exported Functions --------------------------------------------------------*/

/**
  * @brief  Configures the priority grouping: pre-emption priority and subpriority.
  * @param  PriorityGroup: Specifies the priority grouping.
  *         This parameter can be one of the following values:
  *           @arg NVIC_PRIORITYGROUP_0: 0 bits for pre-emption priority, 4 bits for subpriority
  *           @arg NVIC_PRIORITYGROUP_1: 1 bits for pre-emption priority, 3 bits for subpriority
  *           @arg NVIC_PRIORITYGROUP_2: 2 bits for pre-emption priority, 2 bits for subpriority
  *           @arg NVIC_PRIORITYGROUP_3: 3 bits for pre-emption priority, 1 bits for subpriority
  *           @arg NVIC_PRIORITYGROUP_4: 4 bits for pre-emption priority, 0 bits for subpriority
  * @retval None
  */
static inline void NVIC_PriorityGroupConfig(uint32_t PriorityGroup)
{
    HAL_NVIC_SetPriorityGrouping(PriorityGroup);
}

/**
  * @brief  Initializes the NVIC peripheral according to the specified parameters in the NVIC_InitStruct.
  * @param  NVIC_InitStruct: Pointer to a NVIC_InitTypeDef_HAL structure that contains the configuration information.
  * @retval None
  */
static inline void NVIC_Init(NVIC_InitTypeDef_HAL* NVIC_InitStruct)
{
    if (NVIC_InitStruct->IRQChannelCmd == ENABLE)
    {
        HAL_NVIC_SetPriority(NVIC_InitStruct->IRQChannel,
                             NVIC_InitStruct->PreemptionPriority,
                             NVIC_InitStruct->SubPriority);
        HAL_NVIC_EnableIRQ(NVIC_InitStruct->IRQChannel);
    }
    else
    {
        HAL_NVIC_DisableIRQ(NVIC_InitStruct->IRQChannel);
    }
}

/**
  * @brief  Configures the vector table location and offset.
  * @param  NVIC_VectTab: Specifies if the vector table is in RAM or FLASH memory.
  *         This parameter can be one of the following values:
  *           @arg NVIC_VectTab_RAM: Vector Table in RAM
  *           @arg NVIC_VectTab_FLASH: Vector Table in FLASH
  * @param  Offset: Vector Table base offset field. This value must be a multiple of 0x200.
  * @retval None
  */
static inline void NVIC_SetVectorTable(uint32_t NVIC_VectTab, uint32_t Offset)
{
    SCB->VTOR = NVIC_VectTab | (Offset & (uint32_t)0x1FFFFF80);
}

/**
  * @brief  Configures the system to enter low power mode.
  * @param  LowPowerMode: Specifies the low power mode to enter.
  *         This parameter can be one of the following values:
  *           @arg NVIC_LP_SEVONPEND: Wake up on pending interrupt
  *           @arg NVIC_LP_SLEEPDEEP: Deep Sleep mode
  *           @arg NVIC_LP_SLEEPONEXIT: Sleep on ISR exit
  * @param  NewState: ENABLE or DISABLE the specified low power mode.
  * @retval None
  */
static inline void NVIC_SystemLPConfig(uint8_t LowPowerMode, FunctionalState NewState)
{
    if (NewState != DISABLE)
    {
        SCB->SCR |= LowPowerMode;
    }
    else
    {
        SCB->SCR &= (uint32_t)(~(uint32_t)LowPowerMode);
    }
}

/**
  * @brief  Configures the SysTick clock source.
  * @param  SysTick_CLKSource: Specifies the SysTick clock source.
  *         This parameter can be one of the following values:
  *           @arg SysTick_CLKSource_HCLK: AHB clock selected as SysTick clock source
  *           @arg SysTick_CLKSource_HCLK_Div8: AHB clock divided by 8 selected as SysTick clock source
  * @retval None
  */
static inline void SysTick_CLKSourceConfig(uint32_t SysTick_CLKSource)
{
    if (SysTick_CLKSource == SysTick_CLKSource_HCLK)
    {
        SysTick->CTRL |= SysTick_CLKSource_HCLK;
    }
    else
    {
        SysTick->CTRL &= SysTick_CLKSource_HCLK_Div8;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* __MISC_HAL_H */