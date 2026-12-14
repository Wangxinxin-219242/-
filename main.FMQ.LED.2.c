/**
  ******************************************************************************
  * @file    user/main.c
  * @brief   K1 控制 LED 亮灭、K2 控制蜂鸣器响停（外部中断方式，无定时器）
  *
  * 硬件（野火「指南者」STM32F103VET6，依据原理图第 2/3 页）：
  *   - K1 / KEY1 -> PA0（EXTI0），按下为高电平
  *   - K2 / KEY2 -> PC13（EXTI13），按下为高电平
  *   - LED_G     -> PB0，低电平点亮
  *   - BEEP      -> PA8，高电平响
  *
  * 功能：
  *   - K1 按一次：LED 亮；再按一次：LED 灭
  *   - K2 按一次：蜂鸣器响；再按一次：蜂鸣器停
  *
  * 与轮询版的差别：
  *   按键不再靠主循环扫描，而是由 EXTI 外部中断即时响应，
  *   主循环只负责取事件并翻转输出，因此按键更灵敏、不丢短按。
  *   消抖用纯软件延时，未使用 SysTick 或任何 TIM 定时器。
  ******************************************************************************
  */
#include "stm32f10x.h"
#include "bsp_key.h"
#include "bsp_exti.h"
#include "bsp_led.h"
#include "bsp_beep.h"
#include "bsp_delay.h"

int main(void)
{
    /* 1. 输出设备初始化：LED/PB0、蜂鸣器/PA8 */
    LED_GPIO_Config();
    BEEP_GPIO_Config();

    /* 2. 按键外部中断初始化（内部已配置按键 GPIO，无需再调 KEY_GPIO_Config） */
    KEY_EXTI_Config();

    /* 3. 确保全局中断使能（CM3 复位后默认开启，此处显式写出便于理解） */
    __enable_irq();

    /* 4. 上电自检：灯亮 + 蜂鸣器响 0.1s，随后均关闭
     *    若上电蜂鸣器不响，需检查 bsp_beep.h 中 BEEP_ON/OFF 电平定义 */
    BEEP_ON();
    LED_ON();
    Delay_ms(100);
    BEEP_OFF();
    LED_OFF();

    /* 5. 主循环：只处理中断产生的按键事件 */
    while (1) {
        switch (KEY_EXTI_GetEvent()) {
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
