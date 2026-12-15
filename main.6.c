/**
  ******************************************************************************
  * @file    User/main.c
  * @brief   串口命令控制：1=红灯亮 2=红灯灭 3=蜂鸣器响 4=蜂鸣器不响
  *
  * 硬件（野火「指南者」STM32F103VET6）：
  *   - USART1 : PA9(TX) / PA10(RX)，115200 8N1
  *   - 红灯 R : PB5，共阳，低电平点亮
  *   - 蜂鸣器 : PA8，高电平响
  *
  * 说明：本版本不再运行 RGB 自动循环（避免占用 PB5 红灯），
  *       红灯与蜂鸣器完全由串口命令控制。
  ******************************************************************************
  */
#include "stm32f10x.h"
#include "bsp_uart_cmd.h"

int main(void)
{
    /* 初始化红灯 PB5、蜂鸣器 PA8 的 GPIO */
    UART_CMD_GPIO_Init();

    /* 初始化 USART1（115200 8N1） */
    UART_CMD_Init();

    /* 上电提示 */
    UART_SendStr("\r\n==== UART CMD CONTROL START ====\r\n");
    UART_SendStr("1=RED ON  2=RED OFF  3=BEEP ON  4=BEEP OFF\r\n");
    UART_SendStr("Baud=115200 8N1  TX=PA9 RX=PA10\r\n");

    while (1) {
        /* 轮询串口命令，收到 1~4 执行对应动作 */
        UART_CMD_Process();
    }
}
