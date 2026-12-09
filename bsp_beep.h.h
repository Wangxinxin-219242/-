/**
  ******************************************************************************
  * @file    user/bsp_beep.h
  * @brief   野火「指南者」开发板蜂鸣器驱动头文件
  *
  * 原理图依据：野火_指南者原理图_2020-05-06.pdf 第 3 页
  *   - 网络标号 BEEP 连接 MCU 的 PA8（STM32F103VET6 引脚 67）。
  *   - PA8 --R19(1K)-- Q4(S8050 NPN) 基极，发射极接 GND，
  *     集电极接有源蜂鸣器 BEEP1 负端，BEEP1 正端接 3V3；
  *     R12(10K) 为基极下拉，D6(IN4148) 为续流二极管。
  *   - 因此：PA8 输出高电平 -> Q4 导通 -> 蜂鸣器响；低电平 -> 蜂鸣器关。
  ******************************************************************************
  */
#ifndef __BSP_BEEP_H
#define __BSP_BEEP_H

#include "stm32f10x.h"

/* 蜂鸣器引脚定义：BEEP = PA8 */
#define BEEP_GPIO_PORT        GPIOA
#define BEEP_GPIO_CLK         RCC_APB2Periph_GPIOA
#define BEEP_GPIO_PIN         GPIO_Pin_8

/* 高电平响，低电平关（NPN 低边驱动） */
#define BEEP_ON()             GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)
#define BEEP_OFF()            GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)

void BEEP_GPIO_Config(void);
void BEEP_Beep(uint16_t on_ms, uint16_t off_ms);
void BEEP_TwoShortOneLong(void);

#endif /* __BSP_BEEP_H */
