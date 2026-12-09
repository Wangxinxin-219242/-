/**
  ******************************************************************************
  * @file    user/bsp_led.c
  * @brief   板载 RGB LED 绿灯驱动实现（PB0）
  ******************************************************************************
  */
#include "bsp_led.h"

static uint8_t s_led_on = 0;

/**
  * @brief  初始化 LED GPIO：PB0 推挽输出，默认熄灭
  */
void LED_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(LED_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);

    LED_OFF();
    s_led_on = 0;
}

/**
  * @brief  翻转 LED 状态：亮->灭，灭->亮
  */
void LED_Toggle(void)
{
    if (s_led_on) {
        LED_OFF();
        s_led_on = 0;
    } else {
        LED_ON();
        s_led_on = 1;
    }
}
