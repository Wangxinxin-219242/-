/**
  ******************************************************************************
  * @file    User/bsp_uart_cmd.c
  * @brief   USART1 串口命令控制红灯与蜂鸣器
  *
  * 命令：'1'=红灯亮  '2'=红灯灭  '3'=蜂鸣器响  '4'=蜂鸣器不响
  *
  * 说明：
  *   - 本工程未把 stm32f10x_usart.c 加入编译，故串口直接用寄存器操作。
  *   - 红灯=PB5（共阳，低电平亮）；蜂鸣器=PA8。
  *   - 蜂鸣器改用【2kHz 方波】驱动：无源蜂鸣器必须靠方波才响，
  *     有源蜂鸣器加方波同样会响，故两种方式兼容。
  *   - 方波由 SysTick 250us 节拍轮询翻转 PA8 产生，不占用 SysTick_Handler。
  ******************************************************************************
  */
#include "bsp_uart_cmd.h"

/* SysTick 250us 节拍：SystemCoreClock / 4000 = 18000 -> 2kHz 方波(半周期250us) */
#define SYSTICK_LOAD_250US    ((uint32_t)(SystemCoreClock / 4000UL) - 1UL)

static uint8_t s_beep_running = 0;   /* 蜂鸣器鸣叫标志 */

/* ---------------- 内部：发送一个字节（查询方式） ---------------- */
static void UART_SendByte(uint8_t d)
{
    while ((USART1->SR & USART_SR_TXE) == 0) {
    }
    USART1->DR = d;
}

/* ---------------- 发送字符串 ---------------- */
void UART_SendStr(const char *s)
{
    while (*s) {
        UART_SendByte((uint8_t)*s++);
    }
}

/**
  * @brief  初始化 USART1 + SysTick(250us 节拍，轮询方式，不开中断)
  */
void UART_CMD_Init(void)
{
    /* 使能 GPIOA、AFIO、USART1 时钟 */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN | RCC_APB2ENR_USART1EN;

    /* PA9 (TX): CNF=10 复用推挽, MODE=11 50MHz -> 0xB，CRH bits[7:4] */
    GPIOA->CRH &= ~(0xFU << 4);
    GPIOA->CRH |=  (0xBU << 4);

    /* PA10 (RX): CNF=01 浮空输入, MODE=00 -> 0x4，CRH bits[11:8] */
    GPIOA->CRH &= ~(0xFU << 8);
    GPIOA->CRH |=  (0x4U << 8);

    /* 波特率 */
    USART1->BRR = UART_CMD_BRR_VALUE;

    /* 使能 USART：UE + TE + RE */
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;

    /* SysTick：HCLK 时钟，250us 重装，使能计数，不开中断（轮询 CountFlag） */
    SysTick->LOAD = SYSTICK_LOAD_250US;
    SysTick->VAL  = 0UL;
    SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk;
}

/**
  * @brief  红灯 PB5 初始化为推挽输出，默认熄灭
  */
static void RED_GPIO_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

    /* PB5: CNF=00 通用推挽, MODE=11 50MHz -> 0x3，CRL bits[23:20] */
    GPIOB->CRL &= ~(0xFU << 20);
    GPIOB->CRL |=  (0x3U << 20);

    GPIOB->BSRR = GPIO_BSRR_BS5;   /* 高电平 -> 红灯灭（共阳） */
}

/**
  * @brief  蜂鸣器 PA8 初始化为推挽输出，默认关闭
  */
static void BEEP_GPIO_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    /* PA8: CNF=00 通用推挽, MODE=11 50MHz -> 0x3，CRH bits[3:0] */
    GPIOA->CRH &= ~(0xFU << 0);
    GPIOA->CRH |=  (0x3U << 0);

    GPIOA->BRR = GPIO_BRR_BR8;     /* 低电平 -> 蜂鸣器关 */
}

/**
  * @brief  所有外设 GPIO 初始化（主函数调用一次）
  */
void UART_CMD_GPIO_Init(void)
{
    RED_GPIO_Init();
    BEEP_GPIO_Init();
}

/**
  * @brief  蜂鸣器方波：鸣叫时每 250us 翻转 PA8，产生 2kHz 方波
  */
static void BEEP_WaveTick(void)
{
    if (s_beep_running) {
        /* 读 CTRL 会自动清 CountFlag */
        if ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) != 0) {
            GPIOA->ODR ^= GPIO_BRR_BR8;   /* 翻转 PA8（0x0100 = bit8） */
        }
    }
}

/**
  * @brief  命令处理：主循环反复调用。先跑蜂鸣器方波，再解析串口命令
  */
void UART_CMD_Process(void)
{
    uint8_t cmd;

    /* 蜂鸣器方波节拍（必须频繁调用） */
    BEEP_WaveTick();

    if ((USART1->SR & USART_SR_RXNE) == 0) {
        return;   /* 没收到数据 */
    }

    cmd = (uint8_t)USART1->DR;   /* 读 DR 同时清除 RXNE */

    switch (cmd) {
        case CMD_RED_ON:
            GPIOB->BRR  = GPIO_BRR_BR5;   /* PB5 拉低 -> 红灯亮 */
            UART_SendStr("RED ON\r\n");
            break;

        case CMD_RED_OFF:
            GPIOB->BSRR = GPIO_BSRR_BS5;   /* PB5 拉高 -> 红灯灭 */
            UART_SendStr("RED OFF\r\n");
            break;

        case CMD_BEEP_ON:
            s_beep_running = 1;            /* 启动 2kHz 方波 */
            UART_SendStr("BEEP ON\r\n");
            break;

        case CMD_BEEP_OFF:
            s_beep_running = 0;            /* 停止方波 */
            GPIOA->BRR = GPIO_BRR_BR8;     /* PA8 拉低 -> 蜂鸣器关 */
            UART_SendStr("BEEP OFF\r\n");
            break;

        default:
            /* 其他字符原样回显，方便看到串口是通的 */
            UART_SendByte(cmd);
            break;
    }
}
