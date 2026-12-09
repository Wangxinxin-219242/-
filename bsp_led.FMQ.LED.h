/**
  ******************************************************************************
  * @file    user/bsp_led.h
  * @brief   板载 RGB LED 中的绿灯驱动（PB0，低电平点亮）
  ******************************************************************************
  */
#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "stm32f10x.h"

/* 使用 RGB LED 的绿色通道：LED_G = PB0 */
#define LED_GPIO_PORT         GPIOB
#define LED_GPIO_CLK          RCC_APB2Periph_GPIOB
#define LED_GPIO_PIN          GPIO_Pin_0

/* 共阳接法：低电平亮，高电平灭 */
#define LED_ON()              GPIO_ResetBits(LED_GPIO_PORT, LED_GPIO_PIN)
#define LED_OFF()             GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PIN)

void LED_GPIO_Config(void);
void LED_Toggle(void);

#endif /* __BSP_LED_H */
