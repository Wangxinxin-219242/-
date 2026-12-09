/**
  ******************************************************************************
  * @file    user/bsp_rgb.c
  * @brief   野火「指南者」RGB 全彩 LED 驱动实现
  *
  * 硬件：R=PB5，G=PB0，B=PB1，低电平点亮，高电平熄灭。
  ******************************************************************************
  */
#include "bsp_rgb.h"
#include "bsp_delay.h"

/**
  * @brief  初始化 RGB LED GPIO：PB0/PB1/PB5 推挽输出，默认全灭
  */
void RGB_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RGB_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = RGB_PIN_ALL;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(RGB_GPIO_PORT, &GPIO_InitStructure);

    RGB_ALL_OFF();
}

/**
  * @brief  设置 RGB LED 颜色
  * @param  color 颜色编号，见 RGB_Color_TypeDef
  */
void RGB_SetColor(RGB_Color_TypeDef color)
{
    uint16_t on_mask = 0;

    /* 先全部熄灭，再按颜色点亮对应通道，避免串色 */
    RGB_ALL_OFF();

    switch (color) {
        case RGB_COLOR_RED:
            on_mask = RGB_PIN_R;
            break;
        case RGB_COLOR_GREEN:
            on_mask = RGB_PIN_G;
            break;
        case RGB_COLOR_BLUE:
            on_mask = RGB_PIN_B;
            break;
        case RGB_COLOR_YELLOW:
            on_mask = RGB_PIN_R | RGB_PIN_G;
            break;
        case RGB_COLOR_CYAN:
            on_mask = RGB_PIN_G | RGB_PIN_B;
            break;
        case RGB_COLOR_MAGENTA:
            on_mask = RGB_PIN_R | RGB_PIN_B;
            break;
        case RGB_COLOR_WHITE:
            on_mask = RGB_PIN_R | RGB_PIN_G | RGB_PIN_B;
            break;
        case RGB_COLOR_OFF:
        default:
            on_mask = 0;
            break;
    }

    if (on_mask != 0) {
        GPIO_ResetBits(RGB_GPIO_PORT, on_mask);
    }
}

/**
  * @brief  循环显示 7 种颜色
  * @param  hold_ms 每种颜色保持时间（毫秒）
  */
void RGB_ColorCycle(uint32_t hold_ms)
{
    uint8_t i;

    for (i = (uint8_t)RGB_COLOR_RED; i <= (uint8_t)RGB_COLOR_WHITE; i++) {
        RGB_SetColor((RGB_Color_TypeDef)i);
        Delay_ms(hold_ms);
    }
}
