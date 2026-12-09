/**
  ******************************************************************************
  * @file    user/bsp_beep.h
  * @brief   野火「指南者」蜂鸣器驱动头文件（PA8，高电平响，无定时器）
  *
  * 原理图：BEEP = PA8，经 R19(1K) 驱动 NPN 三极管 Q4(S8050)，
  *         高电平 -> 蜂鸣器响；低电平 -> 蜂鸣器关。
  ******************************************************************************
  */
#ifndef __BSP_BEEP_H
#define __BSP_BEEP_H

#include "stm32f10x.h"

#define BEEP_GPIO_PORT        GPIOA
#define BEEP_GPIO_CLK         RCC_APB2Periph_GPIOA
#define BEEP_GPIO_PIN         GPIO_Pin_8

#define BEEP_ON()             GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)
#define BEEP_OFF()            GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)

void BEEP_GPIO_Config(void);
void BEEP_Toggle(void);

#endif /* __BSP_BEEP_H */
