/**
  ******************************************************************************
  * @file    User/bsp_dht11.c
  * @brief   DHT11 驱动（PE6，单总线）+ SysTick 精准 us/ms 延时 + USART1 发送
  *
  * 时序严格依据《DHT11 说明书 奥松电子 2022-12》表7：
  *   Tbe 主机拉低 18~30ms（用 20ms）   Tgo 释放 10~35us（用 30us）
  *   Trel 响应低 78~88us  Treh 响应高 80~92us
  *   TLOW 数据位低 50~58us  TH0 位0高 23~27us  TH1 位1高 68~74us
  *   判位法：低电平结束后延时 40us 再读电平，仍高=1，已低=0
  *   40bit 高位先传，校验和 = 湿度整数+湿度小数+温度整数+温度小数
  *
  * SysTick 采用 24 位自由运行 + 轮询差值（不定义 SysTick_Handler），
  * 避免与 stm32f10x_it.c 中的同名空函数重复定义。
  ******************************************************************************
  */
#include "bsp_dht11.h"

/* 1us 对应的 HCLK 周期数：72MHz -> 72 */
static uint32_t s_fac_us = 72UL;

/* 软件毫秒计数（由 DHT11_Delay_ms 累加，用于 2s 采样节拍） */
static volatile uint32_t s_ms = 0UL;

/* PE6 在 CRL 的 bits[27:24] */
#define DHT11_OUT()   do { GPIOE->CRL &= ~(0xFUL << 24); GPIOE->CRL |= (0x3UL << 24); } while (0)  /* 推挽输出50MHz */
#define DHT11_IN()    do { GPIOE->CRL &= ~(0xFUL << 24); GPIOE->CRL |= (0x8UL << 24); } while (0)  /* 上拉输入 */
#define DHT11_LOW()   (GPIOE->BRR  = GPIO_Pin_6)
#define DHT11_HIGH()  (GPIOE->BSRR = GPIO_Pin_6)
#define DHT11_READ()  ((GPIOE->IDR & GPIO_Pin_6) ? 1U : 0U)

/* ---------------- SysTick 精准延时 ---------------- */

/**
  * @brief  初始化 SysTick：HCLK(72MHz) 时钟源，24 位自由递减，不开启中断
  */
void DHT11_SysTick_Init(void)
{
    s_fac_us = SystemCoreClock / 1000000UL;          /* = 72 */

    SysTick->LOAD = 0x00FFFFFFUL;                    /* 24 位满重装，自由运行 */
    SysTick->VAL  = 0UL;
    SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk;  /* 使能+HCLK，不开 TICKINT */
    s_ms = 0UL;
}

/**
  * @brief  微秒延时：读 VAL 差值累计，跨溢出自动处理
  */
void DHT11_Delay_us(uint32_t us)
{
    uint32_t ticks = us * s_fac_us;
    uint32_t told  = SysTick->VAL;
    uint32_t tnow;
    uint32_t tcnt  = 0UL;
    const uint32_t reload = 0x00FFFFFFUL;

    while (1) {
        tnow = SysTick->VAL;
        if (tnow != told) {
            if (tnow < told) {
                tcnt += told - tnow;                 /* 未溢出 */
            } else {
                tcnt += reload - tnow + told;        /* 溢出回绕 */
            }
            told = tnow;
            if (tcnt >= ticks) {
                break;
            }
        }
    }
}

/**
  * @brief  毫秒延时：内部按 1ms 步进，同时累加软件毫秒计数
  */
void DHT11_Delay_ms(uint32_t ms)
{
    while (ms--) {
        DHT11_Delay_us(1000UL);
        s_ms++;
    }
}

uint32_t DHT11_GetMs(void)
{
    return s_ms;
}

/* ---------------- DHT11 单总线 ---------------- */

void DHT11_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPEEN;              /* 使能 GPIOE 时钟 */
    DHT11_IN();                                      /* 空闲：上拉输入，总线为高 */
    DHT11_HIGH();
}

/**
  * @brief  等待数据线变为指定电平
  * @retval 0=在超时内等到，1=超时
  */
static uint8_t DHT11_WaitLevel(uint8_t level, uint32_t timeout_us)
{
    uint32_t t = 0UL;
    while (DHT11_READ() != level) {
        DHT11_Delay_us(1UL);
        if (++t > timeout_us) {
            return 1;
        }
    }
    return 0;
}

/**
  * @brief  读取一次 DHT11（5 字节 40bit）
  * @param  data : 存放温湿度结果
  * @retval 0=成功，1=无响应/超时/校验失败
  */
uint8_t DHT11_Read(DHT11_Data_TypeDef *data)
{
    uint8_t buf[5] = {0, 0, 0, 0, 0};
    uint8_t i, j;

    /* 1) 主机起始信号：拉低 20ms（Tbe 18~30ms） */
    DHT11_OUT();
    DHT11_LOW();
    DHT11_Delay_ms(20UL);
    DHT11_HIGH();
    DHT11_Delay_us(30UL);                            /* Tgo 释放 10~35us */
    DHT11_IN();                                      /* 切输入，交出总线 */

    /* 2) 等待 DHT11 响应：低 83us -> 高 87us -> 进入第 1 位低电平 */
    if (DHT11_WaitLevel(0U, 100UL)) { return 1; }    /* 等响应低开始 */
    if (DHT11_WaitLevel(1U, 100UL)) { return 1; }    /* 等响应低结束(83us) */
    if (DHT11_WaitLevel(0U, 100UL)) { return 1; }    /* 等响应高结束(87us) */

    /* 3) 读 40bit，高位先传 */
    for (i = 0; i < 5; i++) {
        uint8_t byte = 0;
        for (j = 0; j < 8; j++) {
            if (DHT11_WaitLevel(1U, 100UL)) {        /* 等数据位低电平(50~58us)结束 */
                return 1;
            }
            DHT11_Delay_us(40UL);                    /* 高电平中点采样：TH0=24us(已变低) / TH1=71us(仍高) */
            byte <<= 1;
            if (DHT11_READ()) {
                byte |= 1;
            }
        }
        buf[i] = byte;
    }

    /* 4) 校验和：前 4 字节相加应等于第 5 字节 */
    if (buf[4] != (uint8_t)(buf[0] + buf[1] + buf[2] + buf[3])) {
        return 1;
    }

    data->humi_int = buf[0];
    data->humi_dec = buf[1];
    data->temp_int = buf[2] & 0x7FUL;                 /* bit7 是符号位，屏蔽掉 */
    data->temp_dec = buf[3];
    data->temp_neg = (buf[2] & 0x80UL) ? 1U : 0U;

    /* 5) 释放总线，回到空闲高电平 */
    DHT11_IN();
    return 0;
}

/* ---------------- USART1 发送辅助（PA9/PA10, 115200 8N1） ---------------- */

/* 72MHz / (16*115200) = 39.0625 -> BRR = 0x271 */
#define UART1_BRR_VALUE   0x271UL

void DHT11_USART1_Init(void)
{
    /* 使能 GPIOA、AFIO、USART1 时钟 */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN | RCC_APB2ENR_USART1EN;

    /* PA9(TX): CNF=10 复用推挽, MODE=11 50MHz -> 0xB，CRH bits[7:4] */
    GPIOA->CRH &= ~(0xFUL << 4);
    GPIOA->CRH |=  (0xBUL << 4);

    /* PA10(RX): CNF=01 浮空输入, MODE=00 -> 0x4，CRH bits[11:8] */
    GPIOA->CRH &= ~(0xFUL << 8);
    GPIOA->CRH |=  (0x4UL << 8);

    USART1->BRR = UART1_BRR_VALUE;
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;   /* UE+TE+RE */
}

void USART1_SendByte(uint8_t b)
{
    while ((USART1->SR & USART_SR_TXE) == 0) {
    }
    USART1->DR = b;
}

void USART1_SendStr(const char *s)
{
    while (*s) {
        USART1_SendByte((uint8_t)*s++);
    }
}

/** @brief 发送无符号十进制数（0~65535） */
void USART1_SendNum(uint16_t n)
{
    uint8_t digits[5];
    uint8_t cnt = 0;

    if (n == 0U) {
        USART1_SendByte('0');
        return;
    }
    while (n > 0U) {
        digits[cnt++] = (uint8_t)(n % 10U);
        n /= 10U;
    }
    while (cnt > 0U) {
        USART1_SendByte((uint8_t)('0' + digits[--cnt]));
    }
}
