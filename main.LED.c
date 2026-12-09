/**
  ******************************************************************************
  * @file    user/main.c
  * @brief   野火「指南者」RGB 全彩 LED：7 种颜色循环显示
  *
  * 硬件：STM32F103VET6，RGB LED
  *   - LED_R -> PB5
  *   - LED_G -> PB0
  *   - LED_B -> PB1
  *   共阳接法：低电平点亮，高电平熄灭。
  *
  * 现象：上电后 RGB 灯依次显示
  *       红 -> 绿 -> 蓝 -> 黄 -> 青 -> 品红 -> 白，每种 1 秒，循环往复。
  ******************************************************************************
  */
#include "stm32f10x.h"
#include "bsp_rgb.h"
#include "bsp_delay.h"

#define RGB_HOLD_MS           1000U   /* 每种颜色保持时间，可修改 */

int main(void)
{
    /* 1ms 时基初始化 */
    Delay_Init();

    /* PB0/PB1/PB5 推挽输出，默认全灭 */
    RGB_GPIO_Config();

    while (1) {
        /* 红、绿、蓝、黄、青、品红、白 循环 */
        RGB_ColorCycle(RGB_HOLD_MS);
    }
}
