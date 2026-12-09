/**
  ******************************************************************************
  * @file    user/bsp_beep.h
  * @brief   野火「指南者」开发板蜂鸣器 SOS 求救信号驱动头文件
  *
  * 原理图依据：野火_指南者原理图_2020-05-06.pdf 第 3 页
  *   - 网络标号 BEEP 连接 MCU 的 PA8（STM32F103VET6 引脚 67）。
  *   - PA8 --R19(1K)-- Q4(S8050 NPN) 基极，发射极接 GND，
  *     集电极接有源蜂鸣器 BEEP1 负端，BEEP1 正端接 3V3；
  *     R12(10K) 为基极下拉，D6(IN4148) 为续流二极管。
  *   - 因此：PA8 输出高电平 -> Q4 导通 -> 蜂鸣器响；低电平 -> 蜂鸣器关。
  *
  * SOS 节奏（国际摩尔斯电码）：... --- ...
  *   短鸣 200ms，长鸣 600ms（3 倍短鸣），同一字母内间隔 200ms，
  *   字母之间间隔 600ms，每轮结束后停顿 2000ms。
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

/* SOS 时间参数，单位 ms，可按需修改 */
#define BEEP_DOT_ON_MS        200U   /* 短鸣时长 */
#define BEEP_DASH_ON_MS       600U   /* 长鸣时长 = 3 倍短鸣 */
#define BEEP_ELEM_GAP_MS      200U   /* 同一字母内短/长鸣之间的间隔 */
#define BEEP_LETTER_GAP_MS    600U   /* S、O、S 三个字母之间的间隔 */
#define BEEP_LOOP_GAP_MS      2000U  /* 每轮 SOS 播完后的停顿 */

void BEEP_GPIO_Config(void);
void BEEP_Beep(uint16_t on_ms, uint16_t off_ms);
void BEEP_ThreeShortThreeLong(void);
void BEEP_SOS(void);

#endif /* __BSP_BEEP_H */
