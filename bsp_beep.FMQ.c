/**
  ******************************************************************************
  * @file    user/bsp_beep.c
  * @brief   蜂鸣器开关驱动（无定时器，仅 GPIO 翻转）
  ******************************************************************************
  */
#include "bsp_beep.h"

static uint8_t s_beep_on = 0;

/**
  * @brief  初始化蜂鸣器 GPIO：PA8 推挽输出，默认关闭
  */
void BEEP_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(BEEP_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = BEEP_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStructure);

    BEEP_OFF();
    s_beep_on = 0;
}

/**
  * @brief  翻转蜂鸣器状态：响->不响，不响->响
  */
void BEEP_Toggle(void)
{
    if (s_beep_on) {
        BEEP_OFF();
        s_beep_on = 0;
    } else {
        BEEP_ON();
        s_beep_on = 1;
    }
}
