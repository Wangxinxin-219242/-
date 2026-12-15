/**
  ******************************************************************************
  * @file    User/main.c
  * @brief   SysTick 精准 500ms 驱动 RGB 三色 LED 循环 7 种颜色 + USART1 回显
  *
  * 硬件（野火「指南者」STM32F103VET6）：
  *   - RGB LED：R=PB5，G=PB0，B=PB1（共阳，低电平亮）
  *   - USART1：PA9(TX) / PA10(RX)，115200 8N1
  *
  * 功能：上电后 RGB 灯每 500ms 换一种颜色，红→绿→蓝→黄→青→品红→白 循环；
  *       同时串口收到字符原样回显。
  *
  * 说明：原工程未把 stm32f10x_usart.c 加入编译，串口部分直接用寄存器操作。
  ******************************************************************************
  */
#include "stm32f10x.h"
#include "bsp_systick_rgb.h"

/* ---------------- USART1 波特率（72MHz 下 115200） ---------------- */
#define USART1_BRR_VALUE   0x271U

static void UART1_SendByte(uint8_t d)
{
    while ((USART1->SR & USART_SR_TXE) == 0) {
    }
    USART1->DR = d;
}

static void UART1_SendStr(const char *s)
{
    while (*s) {
        UART1_SendByte((uint8_t)*s++);
    }
}

static void USART1_Config(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN | RCC_APB2ENR_USART1EN;

    /* PA9 (TX): 复用推挽 50MHz */
    GPIOA->CRH &= ~(0xFU << 4);
    GPIOA->CRH |=  (0xBU << 4);
    /* PA10 (RX): 浮空输入 */
    GPIOA->CRH &= ~(0xFU << 8);
    GPIOA->CRH |=  (0x4U << 8);

    USART1->BRR  = USART1_BRR_VALUE;
    USART1->CR1  = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

int main(void)
{
    USART1_Config();

    /* 初始化 SysTick 精准节拍 + RGB LED */
    SysTick_RGB_Init();

    UART1_SendStr("\r\n==== SysTick RGB 7-Color 500ms START ====\r\n");
    UART1_SendStr("R=PB5 G=PB0 B=PB1  |  500ms/color  |  115200 8N1\r\n");

    while (1) {
        /* 非阻塞节拍：每 500ms 自动换一种颜色 */
        SysTick_RGB_Task();

        /* 串口回显：收到一个字符立即原样发回 */
        if (USART1->SR & USART_SR_RXNE) {
            uint8_t d = (uint8_t)USART1->DR;   /* 读 DR 同时清 RXNE */
            UART1_SendByte(d);
        }
    }
}
