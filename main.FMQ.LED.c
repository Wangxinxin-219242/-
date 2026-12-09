/**
  ******************************************************************************
  * @file    user/main.c
  * @brief   K1 控制 LED 亮灭，K2 控制蜂鸣器响停（不使用任何定时器）
  *
  * 硬件（野火「指南者」STM32F103VET6）：
  *   - K1 / KEY1 -> PA0，按下为高电平
  *   - K2 / KEY2 -> PC13，按下为高电平
  *   - LED      -> RGB 绿灯 PB0（低电平亮）
  *   - BEEP     -> PA8（高电平响）
  *
  * 功能：
  *   - K1 按一次：LED 亮；再按一次：LED 灭
  *   - K2 按一次：蜂鸣器响；再按一次：蜂鸣器停
  *
  * 消抖与扫描全部使用纯软件延时，未使用 SysTick 或任何 TIM 定时器。
  ******************************************************************************
  */
#include "stm32f10x.h"
#include "bsp_key.h"
#include "bsp_led.h"
#include "bsp_beep.h"
#include "bsp_delay.h"

int main(void)
{
    uint32_t i;

    /* 初始化 GPIO（无定时器初始化） */
    LED_GPIO_Config();
    BEEP_GPIO_Config();
    KEY_GPIO_Config();

    /* 上电自检：蜂鸣器响一下、绿灯亮一下，约 0.3 秒
     * 用来确认蜂鸣器电平和 LED 硬件正常；若上电蜂鸣器不响，
     * 说明 BEEP_ON 电平需要翻转（把 bsp_beep.h 里 BEEP_ON/OFF 对调）。 */
    BEEP_ON();
    LED_ON();
    for (i = 0; i < 3; i++) {
        Delay_ms(100);
    }
    BEEP_OFF();
    LED_OFF();
    for (i = 0; i < 5; i++) {
        Delay_ms(100);
    }

    while (1) {
        switch (KEY_Scan()) {
            case KEY1_PRESSED:
                LED_Toggle();
                break;

            case KEY2_PRESSED:
                BEEP_Toggle();
                break;

            case KEY_NONE:
            default:
                break;
        }
    }
}
