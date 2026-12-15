/**
  ******************************************************************************
  * @file    User/bsp_systick_rgb.h
  * @brief   SysTick 精准 500ms 节拍驱动 RGB 全彩 LED 循环显示 7 种颜色
  *
  * 硬件（野火「指南者」STM32F103VET6）：
  *   - LED_R -> PB5，LED_G -> PB0，LED_B -> PB1
  *   - 共阳接法：低电平点亮，高电平熄灭
  *
  * 实现方式：
  *   - 使用 Cortex-M3 内核 SysTick 定时器，时钟源 HCLK = 72MHz
  *   - 每 1ms 产生一次 CountFlag（LOAD = 72000 - 1）
  *   - 采用【轮询 CountFlag】方式，不占用 SysTick_Handler 中断，
  *     因此不会与 stm32f10x_it.c 中已定义的 SysTick_Handler 冲突
  *   - 累计 500 个 1ms 节拍 = 精准 500ms，切换一种颜色
  *
  * 7 种颜色：红、绿、蓝、黄(R+G)、青(G+B)、品红(R+B)、白(R+G+B)
  ******************************************************************************
  */
#ifndef __BSP_SYSTICK_RGB_H
#define __BSP_SYSTICK_RGB_H

#include "stm32f10x.h"

/* RGB LED 引脚定义：全部在 GPIOB */
#define SYSTICK_RGB_GPIO_PORT   GPIOB
#define SYSTICK_RGB_GPIO_CLK    RCC_APB2Periph_GPIOB
#define SYSTICK_RGB_PIN_R       GPIO_Pin_5
#define SYSTICK_RGB_PIN_G       GPIO_Pin_0
#define SYSTICK_RGB_PIN_B       GPIO_Pin_1
#define SYSTICK_RGB_PIN_ALL     (SYSTICK_RGB_PIN_R | SYSTICK_RGB_PIN_G | SYSTICK_RGB_PIN_B)

/* 共阳低电平点亮 */
#define SYSTICK_RGB_R_ON()      GPIO_ResetBits(SYSTICK_RGB_GPIO_PORT, SYSTICK_RGB_PIN_R)
#define SYSTICK_RGB_R_OFF()     GPIO_SetBits(SYSTICK_RGB_GPIO_PORT, SYSTICK_RGB_PIN_R)
#define SYSTICK_RGB_G_ON()      GPIO_ResetBits(SYSTICK_RGB_GPIO_PORT, SYSTICK_RGB_PIN_G)
#define SYSTICK_RGB_G_OFF()     GPIO_SetBits(SYSTICK_RGB_GPIO_PORT, SYSTICK_RGB_PIN_G)
#define SYSTICK_RGB_B_ON()      GPIO_ResetBits(SYSTICK_RGB_GPIO_PORT, SYSTICK_RGB_PIN_B)
#define SYSTICK_RGB_B_OFF()     GPIO_SetBits(SYSTICK_RGB_GPIO_PORT, SYSTICK_RGB_PIN_B)
#define SYSTICK_RGB_ALL_OFF()   GPIO_SetBits(SYSTICK_RGB_GPIO_PORT, SYSTICK_RGB_PIN_ALL)

/* 每种颜色保持时间：500ms（SysTick 1ms 节拍 × 500） */
#define SYSTICK_RGB_HOLD_MS     500U

/* 7 种颜色编号，从 0 连续递增，便于循环 */
typedef enum {
    SYSTICK_COLOR_RED = 0,    /* 红   R       */
    SYSTICK_COLOR_GREEN,      /* 绿     G     */
    SYSTICK_COLOR_BLUE,       /* 蓝       B   */
    SYSTICK_COLOR_YELLOW,     /* 黄   R+G     */
    SYSTICK_COLOR_CYAN,       /* 青     G+B   */
    SYSTICK_COLOR_MAGENTA,    /* 品红 R+  B   */
    SYSTICK_COLOR_WHITE,      /* 白   R+G+B   */
    SYSTICK_COLOR_NUM         /* 颜色总数 = 7 */
} SysTickRGB_Color_TypeDef;

void SysTick_RGB_Init(void);
void SysTick_RGB_SetColor(SysTickRGB_Color_TypeDef color);
void SysTick_RGB_ColorCycle(void);
void SysTick_RGB_Task(void);   /* 非阻塞节拍任务，放在主循环里调用 */

#endif /* __BSP_SYSTICK_RGB_H */
