/**
  ******************************************************************************
  * @file    user/bsp_key.c
  * @brief   K1/K2 按键扫描：软件消抖 + 按下沿检测（不使用定时器）
  ******************************************************************************
  */
#include "bsp_key.h"
#include "bsp_delay.h"

/* 上一次的按键状态，用于检测"刚按下"事件 */
static uint8_t s_key1_last = KEY_OFF;
static uint8_t s_key2_last = KEY_OFF;

/**
  * @brief  初始化 K1(PA0)、K2(PC13) 为浮空输入
  *
  * 关键：野火指南者按键电路是"外部 10K 下拉 + 按键接 3V3"，
  *       所以必须用浮空输入（GPIO_Mode_IN_FLOATING），由外部电阻决定电平。
  *       不要用内部下拉 IPD —— 尤其 PC13 属于备份域(RTC/VBAT)引脚，
  *       内部下拉行为与普通 IO 不同，会导致 K2 始终读不到按下沿。
  *
  * 保险：先使能 PWR/BKP 时钟并解除备份域写保护，避免 PC13 被 RTC/Tamper 占用。
  */
void KEY_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 备份域解锁（寄存器直写，不引入 PWR/BKP 库文件），保证 PC13 可作普通 GPIO 输入 */
    RCC->APB1ENR |= (1UL << 28) | (1UL << 27);   /* PWREN | BKPEN */
    PWR->CR |= (1UL << 8);                        /* DBP: 允许访问备份域 */

    RCC_APB2PeriphClockCmd(KEY1_GPIO_CLK | KEY2_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = KEY1_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = KEY2_GPIO_PIN;
    GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStructure);
}

/**
  * @brief  扫描按键，返回"刚按下"的按键编号
  * @retval KEY_NONE / KEY1_PRESSED / KEY2_PRESSED
  *
  * 只有从松开变为按下才返回一次按键事件，长按不会连续触发。
  * 消抖使用纯软件延时 Delay_ms()，未使用任何定时器。
  */
uint8_t KEY_Scan(void)
{
    uint8_t key1_now;
    uint8_t key2_now;
    uint8_t ret = KEY_NONE;

    key1_now = KEY1_READ();
    if (key1_now != s_key1_last) {
        Delay_ms(20);                       /* 软件消抖 */
        key1_now = KEY1_READ();
        if (key1_now != s_key1_last) {
            s_key1_last = key1_now;
            if (key1_now == KEY_ON) {
                ret = KEY1_PRESSED;
            }
        }
    }

    key2_now = KEY2_READ();
    if (key2_now != s_key2_last) {
        Delay_ms(20);                       /* 软件消抖 */
        key2_now = KEY2_READ();
        if (key2_now != s_key2_last) {
            s_key2_last = key2_now;
            if (key2_now == KEY_ON) {
                ret = KEY2_PRESSED;
            }
        }
    }

    return ret;
}
