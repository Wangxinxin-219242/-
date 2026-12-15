/**
  ******************************************************************************
  * @file    User/bsp_systick_rgb.c
  * @brief   SysTick 精准 500ms 节拍驱动 RGB 全彩 LED 循环显示 7 种颜色
  *
  * 说明：SysTick 每 1ms 置位 CountFlag，轮询计数 500 次得精准 500ms。
  *       不使用 SysTick 中断，不定义 SysTick_Handler，避免重复定义。
  ******************************************************************************
  */
#include "bsp_systick_rgb.h"

/* SysTick 重装值：HCLK = SystemCoreClock = 72MHz，72000 个时钟 = 1ms，减 1 因为从 LOAD 倒数到 0 */
#define SYSTICK_LOAD_1MS    ((uint32_t)(SystemCoreClock / 1000UL) - 1UL)   /* = 71999 */

/**
  * @brief  初始化 RGB GPIO + SysTick（1ms 节拍，轮询方式，不开中断）
  */
void SysTick_RGB_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 1. 使能 GPIOB 时钟 */
    RCC_APB2PeriphClockCmd(SYSTICK_RGB_GPIO_CLK, ENABLE);

    /* 2. PB0/PB1/PB5 推挽输出，50MHz */
    GPIO_InitStructure.GPIO_Pin   = SYSTICK_RGB_PIN_ALL;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(SYSTICK_RGB_GPIO_PORT, &GPIO_InitStructure);

    /* 3. 初始全灭 */
    SYSTICK_RGB_ALL_OFF();

    /* 4. 配置 SysTick：时钟源=HCLK(72MHz)，重装值=1ms，使能计数器，不使能中断 */
    SysTick->LOAD = SYSTICK_LOAD_1MS;
    SysTick->VAL  = 0UL;
    /* CTRL: ENABLE=1, TICKINT=0(轮询), CLKSOURCE=1(HCLK) */
    SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk;
}

/**
  * @brief  等待 1ms（轮询 SysTick 的 CountFlag，读到 1 时自动清零）
  */
static void SysTick_Wait1ms(void)
{
    /* COUNTFLAG 在计数到 0 时置 1，读 CTRL 会自动清 0 */
    while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0) {
    }
}

/**
  * @brief  精准毫秒延时：基于 SysTick 1ms 节拍
  * @param  ms 延时毫秒数
  */
static void SysTick_DelayMs(uint32_t ms)
{
    while (ms--) {
        SysTick_Wait1ms();
    }
}

/**
  * @brief  设置 RGB LED 颜色（先全灭再点亮对应通道，避免串色）
  * @param  color 颜色编号，见 SysTickRGB_Color_TypeDef
  */
void SysTick_RGB_SetColor(SysTickRGB_Color_TypeDef color)
{
    uint16_t on_mask = 0;

    /* 先全部熄灭 */
    SYSTICK_RGB_ALL_OFF();

    switch (color) {
        case SYSTICK_COLOR_RED:
            on_mask = SYSTICK_RGB_PIN_R;
            break;
        case SYSTICK_COLOR_GREEN:
            on_mask = SYSTICK_RGB_PIN_G;
            break;
        case SYSTICK_COLOR_BLUE:
            on_mask = SYSTICK_RGB_PIN_B;
            break;
        case SYSTICK_COLOR_YELLOW:
            on_mask = SYSTICK_RGB_PIN_R | SYSTICK_RGB_PIN_G;
            break;
        case SYSTICK_COLOR_CYAN:
            on_mask = SYSTICK_RGB_PIN_G | SYSTICK_RGB_PIN_B;
            break;
        case SYSTICK_COLOR_MAGENTA:
            on_mask = SYSTICK_RGB_PIN_R | SYSTICK_RGB_PIN_B;
            break;
        case SYSTICK_COLOR_WHITE:
            on_mask = SYSTICK_RGB_PIN_R | SYSTICK_RGB_PIN_G | SYSTICK_RGB_PIN_B;
            break;
        default:
            on_mask = 0;
            break;
    }

    /* 共阳：低电平点亮对应通道 */
    if (on_mask != 0) {
        GPIO_ResetBits(SYSTICK_RGB_GPIO_PORT, on_mask);
    }
}

/**
  * @brief  7 种颜色无限循环，每种精确保持 500ms（阻塞式，纯灯演示用）
  */
void SysTick_RGB_ColorCycle(void)
{
    uint8_t i = 0;

    while (1) {
        SysTick_RGB_SetColor((SysTickRGB_Color_TypeDef)i);
        SysTick_DelayMs(SYSTICK_RGB_HOLD_MS);   /* 精准 500ms */
        i++;
        if (i >= (uint8_t)SYSTICK_COLOR_NUM) {
            i = 0;
        }
    }
}

/**
  * @brief  非阻塞节拍任务：放到主循环反复调用，累计 500ms 自动换下一色。
  *         这样主循环还能同时处理串口回显等其他事情。
  */
void SysTick_RGB_Task(void)
{
    static uint8_t color_index = 0;
    static uint32_t ms_count = 0;

    /* 每检测到一次 1ms 节拍就加 1（读 CTRL 会自动清 CountFlag） */
    if ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) != 0) {
        ms_count++;

        if (ms_count >= SYSTICK_RGB_HOLD_MS) {   /* 满 500ms */
            ms_count = 0;
            SysTick_RGB_SetColor((SysTickRGB_Color_TypeDef)color_index);
            color_index++;
            if (color_index >= (uint8_t)SYSTICK_COLOR_NUM) {
                color_index = 0;
            }
        }
    }
}
