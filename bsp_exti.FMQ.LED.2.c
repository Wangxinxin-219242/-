/**
  ******************************************************************************
  * @file    user/bsp_exti.h
  * @brief   野火「指南者」K1/K2 外部中断驱动头文件（无定时器）
  *
  * 原理图依据：野火_指南者原理图_2020-05-06.pdf 第 2 页「按键」
  *   - K1 / KEY1 -> PA0，按下为高电平（外部下拉 + RC 消抖）
  *   - K2 / KEY2 -> PC13，按下为高电平（外部下拉 + RC 消抖）
  *
  * 说明：
  *   本模块用 EXTI 外部中断替代主循环轮询，按键动作会立即产生中断，
  *   中断内用纯软件延时消抖（Delay_ms，由 bsp_delay.c 实现），
  *   不占用 SysTick 或任何 TIM 定时器。
  ******************************************************************************
  */
#ifndef __BSP_EXTI_H
#define __BSP_EXTI_H

#include "stm32f10x.h"
#include "bsp_key.h"

/* EXTI 线号（本工程未提供 stm32f10x_exti.h，直接用位掩码） */
#define KEY1_EXTI_LINE          (1UL << 0)   /* PA0 -> EXTI0  */
#define KEY2_EXTI_LINE          (1UL << 13)  /* PC13 -> EXTI13 */

/**
  * @brief  配置 PA0/PC13 为外部中断输入：双边沿触发 + NVIC 使能
  * @note   内部已调用 KEY_GPIO_Config()，主函数无需再单独初始化按键 GPIO
  */
void KEY_EXTI_Config(void);

/**
  * @brief  取走一次「按键按下」事件（读取后自动清除）
  * @retval KEY1_PRESSED / KEY2_PRESSED / KEY_NONE
  */
uint8_t KEY_EXTI_GetEvent(void);

#endif /* __BSP_EXTI_H */
