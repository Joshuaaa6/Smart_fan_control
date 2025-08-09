#include "soft_spi.h"

// 软件 SPI 初始化
void Soft_SPI_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 启用 GPIO 时钟
    __HAL_RCC_GPIOA_CLK_ENABLE();

    // 配置 SCL 和 SDA 为输出模式
    GPIO_InitStruct.Pin = LCD_SCL_GPIO_PIN | LCD_SDA_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(LCD_SCL_GPIO_PORT, &GPIO_InitStruct);

    // 配置 RST、DC、CS、BLK 为输出模式
    GPIO_InitStruct.Pin = LCD_RST_GPIO_PIN | LCD_DC_GPIO_PIN | LCD_CS_GPIO_PIN | LCD_BLK_GPIO_PIN;
    HAL_GPIO_Init(LCD_RST_GPIO_PORT, &GPIO_InitStruct);

    // 初始化引脚状态
    LCD_SCL_LOW();
    LCD_SDA_LOW();
    LCD_RST_HIGH();
    LCD_DC_HIGH();
    LCD_CS_HIGH();
    LCD_BLK_ON();
}

// 软件 SPI 发送 1 字节数据
void Soft_SPI_WriteByte(uint8_t data) {
    for (uint8_t i = 0; i < 8; i++) {
        // 设置 SDA 引脚
        if (data & 0x80) {
            LCD_SDA_HIGH();
        } else {
            LCD_SDA_LOW();
        }
        data <<= 1;

        // 产生时钟脉冲
        LCD_SCL_HIGH();
        __NOP(); __NOP(); __NOP(); __NOP(); // 短暂延时，约 4 个时钟周期
        LCD_SCL_LOW();
        __NOP(); __NOP(); __NOP(); __NOP(); // 短暂延时，约 4 个时钟周期
    }
}

// 软件 SPI 发送多字节数据
void Soft_SPI_WriteBytes(uint8_t *data, uint16_t size) {
    for (uint16_t i = 0; i < size; i++) {
        Soft_SPI_WriteByte(data[i]);
    }
}