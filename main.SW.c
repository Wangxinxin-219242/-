/**
  ******************************************************************************
  * @file    User/main.c
  * @brief   DHT11 温湿度 -> USART1 -> PC，每 2 秒上报一次（SysTick 精准定时）
  *
  * 目标效果（野火多功能调试助手，115200 8N1）：
  *   ==== Task08 DHT11 -> USART1 -> PC (SysTick timing) ====
  *   Baud 115200 8-N-1. Sampling DHT11 every 2 seconds.
  *   KEY1 toggles LED, KEY2 toggles BEEP. Type a char to echo.
  *   Temp:29C Humi:16%
  *   Temp:29C Humi:16%
  *   ...
  *
  * 硬件（野火「指南者」STM32F103VET6）：
  *   - DHT11 DATA : PE6
  *   - USART1     : PA9(TX) / PA10(RX)
  *   - KEY1=PA0   : 切换 LED(PB0)
  *   - KEY2=PC13  : 切换蜂鸣器(PA8)
  ******************************************************************************
  */
#include "stm32f10x.h"
#include "bsp_dht11.h"
#include "bsp_key.h"
#include "bsp_led.h"
#include "bsp_beep.h"

int main(void)
{
    DHT11_Data_TypeDef dht;
    uint8_t key;
    uint8_t err;
    uint32_t last_sample;

    /* 外设初始化 */
    DHT11_USART1_Init();       /* USART1 115200 8N1 */
    DHT11_SysTick_Init();      /* SysTick 精准时基（轮询，无中断） */
    DHT11_Init();              /* DHT11 数据脚 PE6 */
    KEY_GPIO_Config();         /* KEY1=PA0, KEY2=PC13 */
    LED_GPIO_Config();         /* LED=PB0 */
    BEEP_GPIO_Config();        /* BEEP=PA8 */

    /* 开机横幅（与调试助手截图一致） */
    USART1_SendStr("\r\n==== Task08 DHT11 -> USART1 -> PC (SysTick timing) ====\r\n");
    USART1_SendStr("Baud 115200 8-N-1. Sampling DHT11 every 2 seconds.\r\n");
    USART1_SendStr("KEY1 toggles LED, KEY2 toggles BEEP. Type a char to echo.\r\n");

    /* DHT11 上电后需等待 2s 越过不稳定期（说明书要求） */
    DHT11_Delay_ms(2000UL);
    last_sample = DHT11_GetMs();

    while (1) {
        /* 1) 按键：KEY1 切 LED，KEY2 切蜂鸣器 */
        key = KEY_Scan();
        if (key == KEY1_PRESSED) {
            LED_Toggle();
        } else if (key == KEY2_PRESSED) {
            BEEP_Toggle();
        }

        /* 2) 串口字符回显：收到什么就发回什么 */
        if ((USART1->SR & USART_SR_RXNE) != 0) {
            uint8_t ch = (uint8_t)USART1->DR;        /* 读 DR 自动清 RXNE */
            USART1_SendByte(ch);
        }

        /* 3) 每 2 秒采样一次并上报 */
        if ((DHT11_GetMs() - last_sample) >= 2000UL) {
            last_sample = DHT11_GetMs();

            err = DHT11_Read(&dht);
            if (err == 0U) {
                USART1_SendStr("Temp:");
                USART1_SendNum(dht.temp_int);
                USART1_SendStr("C Humi:");
                USART1_SendNum(dht.humi_int);
                USART1_SendStr("%\r\n");
            }
            /* 读取失败则跳过本次，2 秒后自动重试 */
        }
    }
}
