/**
  ******************************************************************************
  * @file    User/bsp_uart_cmd.h
  * @brief   USART1 串口命令控制：1=红灯亮 2=红灯灭 3=蜂鸣器响 4=蜂鸣器停
  *
  * 硬件（野火「指南者」STM32F103VET6）：
  *   - USART1 : PA9(TX) / PA10(RX)，115200 8N1
  *   - 红灯 R : PB5，共阳，低电平点亮
  *   - 蜂鸣器 : PA8，2kHz 方波驱动（无源/有源蜂鸣器均可响）
  *
  * 命令表（串口助手"手动发送"，不要勾"十六进制发送"）：
  *   '1' -> 红灯亮      '2' -> 红灯灭
  *   '3' -> 蜂鸣器响    '4' -> 蜂鸣器不响
  ******************************************************************************
  */
#ifndef __BSP_UART_CMD_H
#define __BSP_UART_CMD_H

#include "stm32f10x.h"

/* USART1 波特率寄存器值：72MHz / (16*115200) = 39.0625 -> 0x271 */
#define UART_CMD_BRR_VALUE   0x271U

/* 命令字符 */
#define CMD_RED_ON       '1'
#define CMD_RED_OFF      '2'
#define CMD_BEEP_ON      '3'
#define CMD_BEEP_OFF     '4'

void UART_CMD_Init(void);
void UART_CMD_GPIO_Init(void);
void UART_CMD_Process(void);
void UART_SendStr(const char *s);

#endif /* __BSP_UART_CMD_H */
