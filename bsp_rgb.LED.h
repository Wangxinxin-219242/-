/**
  ******************************************************************************
  * @file    user/bsp_rgb.h
  * @brief   野火「指南者」开发板 RGB 全彩 LED 驱动头文件
  *
  * 原理图依据：野火_指南者原理图_2020-05-06.pdf 第 2 页 RGBLED_5MM
  *   - LED_R -> PB5 (TIM3_CH2)
  *   - LED_G -> PB0 (TIM3_CH3)
  *   - LED_B -> PB1 (TIM3_CH4)
  *   - 共阳接法：低电平点亮，高电平熄灭。
  *
  * 可显示 7 种颜色：红、绿、蓝、黄(红+绿)、青(绿+蓝)、
  *                   紫/品红(红+蓝)、白(红+绿+蓝)，外加全灭。
  ******************************************************************************
  */
#ifndef __BSP_RGB_H
#define __BSP_RGB_H

#include "stm32f10x.h"

/* RGB LED 引脚定义：全部在 GPIOB */
#define RGB_GPIO_PORT         GPIOB
#define RGB_GPIO_CLK          RCC_APB2Periph_GPIOB
#define RGB_PIN_R             GPIO_Pin_5
#define RGB_PIN_G             GPIO_Pin_0
#define RGB_PIN_B             GPIO_Pin_1
#define RGB_PIN_ALL           (RGB_PIN_R | RGB_PIN_G | RGB_PIN_B)

/* 共阳低电平点亮 */
#define RGB_R_ON()            GPIO_ResetBits(RGB_GPIO_PORT, RGB_PIN_R)
#define RGB_R_OFF()           GPIO_SetBits(RGB_GPIO_PORT, RGB_PIN_R)
#define RGB_G_ON()            GPIO_ResetBits(RGB_GPIO_PORT, RGB_PIN_G)
#define RGB_G_OFF()           GPIO_SetBits(RGB_GPIO_PORT, RGB_PIN_G)
#define RGB_B_ON()            GPIO_ResetBits(RGB_GPIO_PORT, RGB_PIN_B)
#define RGB_B_OFF()           GPIO_SetBits(RGB_GPIO_PORT, RGB_PIN_B)
#define RGB_ALL_OFF()         GPIO_SetBits(RGB_GPIO_PORT, RGB_PIN_ALL)

/* 7 种颜色 + 熄灭，颜色编号从 0 开始连续，便于循环 */
typedef enum {
    RGB_COLOR_RED = 0,    /* 红   R       */
    RGB_COLOR_GREEN,      /* 绿     G     */
    RGB_COLOR_BLUE,       /* 蓝       B   */
    RGB_COLOR_YELLOW,     /* 黄   R+G     */
    RGB_COLOR_CYAN,       /* 青     G+B   */
    RGB_COLOR_MAGENTA,    /* 品红 R+  B   */
    RGB_COLOR_WHITE,      /* 白   R+G+B   */
    RGB_COLOR_OFF         /* 熄灭         */
} RGB_Color_TypeDef;

void RGB_GPIO_Config(void);
void RGB_SetColor(RGB_Color_TypeDef color);
void RGB_ColorCycle(uint32_t hold_ms);

#endif /* __BSP_RGB_H */
