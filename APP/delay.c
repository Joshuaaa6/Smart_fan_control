/***************STM32F103C8T6**********************
 * 文件名  ：delay.c
 * 描述    ：delay精确延时	
 * 备注    ：采用系统定时器SysTick  

********************LIGEN*************************/

#include "delay.h"
#include "stm32f1xx_hal.h"

static uint8_t fac_us = 0; // us延时倍乘数

/**
  * @brief  初始化延时函数
  * @param  SYSCLK: 系统时钟频率 (单位: MHz)
  * @retval 无
  */
void delay_init(uint8_t SYSCLK)
{
    // SysTick 时钟源设置为 HCLK
    HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
    fac_us = SYSCLK; // 1 us 延时倍乘数
}

/**
  * @brief  毫秒级延时
  * @param  nms: 要延时的毫秒数
  * @retval 无
  */
void delay_ms(uint16_t nms)
{
    HAL_Delay(nms); // 使用 HAL 库提供的延时函数
}

/**
  * @brief  微秒级延时
  * @param  nus: 要延时的微秒数
  * @retval 无
  */
void delay_us(uint32_t nus)
{
    uint32_t ticks = nus * fac_us; // 计算需要的时钟周期数
    uint32_t start_tick = SysTick->VAL; // 获取当前 SysTick 值
    uint32_t reload = SysTick->LOAD;   // SysTick 重装载值
    uint32_t now_tick;

    do
    {
        now_tick = SysTick->VAL; // 获取当前 SysTick 值
        if (now_tick <= start_tick)
        {
            // 正常倒计数
            ticks -= (start_tick - now_tick);
        }
        else
        {
            // 发生重装载
            ticks -= (start_tick + reload - now_tick);
        }
        start_tick = now_tick;
    } while (ticks > 0);
}