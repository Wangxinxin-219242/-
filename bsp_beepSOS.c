/**
  ******************************************************************************
  * @file    user/bsp_beep.c
  * @brief   野火「指南者」开发板蜂鸣器驱动 + SOS 求救信号
  *
  * 硬件：PA8 经 R19(1K) 驱动 NPN 三极管 Q4(S8050)，高电平蜂鸣器响。
  * 时基：由 bsp_delay.c 中的 SysTick 提供 1ms 延时。
  ******************************************************************************
  */
#include "bsp_beep.h"
#include "bsp_delay.h"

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
}

/**
  * @brief  蜂鸣器鸣叫一次
  * @param  on_ms  响的时长（毫秒）
  * @param  off_ms 响完之后静音的时长（毫秒）
  */
void BEEP_Beep(uint16_t on_ms, uint16_t off_ms)
{
    BEEP_ON();
    Delay_ms(on_ms);
    BEEP_OFF();
    Delay_ms(off_ms);
}

/**
  * @brief  三短三长：先 3 声短鸣，再 3 声长鸣，最后停顿一轮
  *         短鸣 200ms，长鸣 600ms，每声之间间隔 200ms
  */
void BEEP_ThreeShortThreeLong(void)
{
    uint8_t i;

    /* ... 三短 */
    for (i = 0; i < 3; i++) {
        BEEP_Beep(BEEP_DOT_ON_MS, BEEP_ELEM_GAP_MS);
    }

    /* --- 三长 */
    for (i = 0; i < 3; i++) {
        BEEP_Beep(BEEP_DASH_ON_MS, BEEP_ELEM_GAP_MS);
    }

    /* 一轮结束后停顿 */
    Delay_ms(BEEP_LOOP_GAP_MS);
}

/**
  * @brief  标准 SOS 求救信号：... --- ... （三短、三长、再三短）
  *         上电后循环播放；若只需要"三短三长"，把 main.c 中的
  *         BEEP_SOS() 改为 BEEP_ThreeShortThreeLong() 即可。
  */
void BEEP_SOS(void)
{
    uint8_t i;

    /* S：三短 */
    for (i = 0; i < 3; i++) {
        BEEP_Beep(BEEP_DOT_ON_MS, BEEP_ELEM_GAP_MS);
    }
    Delay_ms(BEEP_LETTER_GAP_MS - BEEP_ELEM_GAP_MS);

    /* O：三长 */
    for (i = 0; i < 3; i++) {
        BEEP_Beep(BEEP_DASH_ON_MS, BEEP_ELEM_GAP_MS);
    }
    Delay_ms(BEEP_LETTER_GAP_MS - BEEP_ELEM_GAP_MS);

    /* S：三短 */
    for (i = 0; i < 3; i++) {
        BEEP_Beep(BEEP_DOT_ON_MS, BEEP_ELEM_GAP_MS);
    }

    /* 一轮结束后停顿 */
    Delay_ms(BEEP_LOOP_GAP_MS);
}
