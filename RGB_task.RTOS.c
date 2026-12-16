/**
  ******************************************************************************
  * @file    User/RGB_task.c
  * @brief   RGB 七彩灯任务：每 500ms 切换一种颜色，7 色循环闪烁
  *
  * 7 种颜色：红 -> 绿 -> 蓝 -> 黄(R+G) -> 青(G+B) -> 品红(R+B) -> 白(R+G+B)
  *
  * 【RTOS 设计】
  *   本任务是纯周期任务：设置颜色后调用 vTaskDelay(RGB_HOLD_MS) 主动阻塞让出 CPU。
  *   500ms 到点后切换下一色，绝不长期独占 CPU，符合时间片轮转调度要求。
  *   不再像裸机版那样用 SysTick 做延时（SysTick 已被内核作为系统节拍占用）。
  ******************************************************************************
  */
#include "RGB_task.h"
#include "rtos_task.h"          /* FreeRTOS.h / task.h / pdMS_TO_TICKS */

/* 7 种颜色的引脚点亮组合（共阳低电平有效）：bit 置 1 表示该通道点亮 */
#define C_RED       (0x01U)                 /* R                    */
#define C_GREEN     (0x02U)                 /*   G                  */
#define C_BLUE      (0x04U)                 /*     B                */
#define C_YELLOW    (C_RED  | C_GREEN)      /* R+G                  */
#define C_CYAN      (C_GREEN| C_BLUE)       /*   G+B                */
#define C_MAGENTA   (C_RED  | C_BLUE)       /* R+  B                */
#define C_WHITE     (C_RED  | C_GREEN| C_BLUE) /* R+G+B              */

/* 颜色表：与 bsp_rgb.h 的 RGB_Color_TypeDef 顺序一致 */
static const uint8_t s_color_table[7] = {
    C_RED, C_GREEN, C_BLUE, C_YELLOW, C_CYAN, C_MAGENTA, C_WHITE
};

/**
  * @brief  按位组合点亮对应颜色通道
  * @param  bits: bit0=R, bit1=G, bit2=B，置 1 表示点亮（输出低电平）
  */
static void RGB_ApplyColor(uint8_t bits)
{
    /* 先全部熄灭，再点亮需要的通道 */
    RGB_ALL_OFF();

    if (bits & 0x01U) { RGB_R_ON(); }
    if (bits & 0x02U) { RGB_G_ON(); }
    if (bits & 0x04U) { RGB_B_ON(); }
}

void RGB_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RGB_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = RGB_PIN_ALL;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(RGB_GPIO_PORT, &GPIO_InitStructure);

    RGB_ALL_OFF();
}

/**
  * @brief  RGB 七彩灯任务入口
  */
void RGB_Task(void *arg)
{
    uint8_t idx = 0U;

    (void)arg;

    for (;;) {
        RGB_ApplyColor(s_color_table[idx]);          /* 点亮当前颜色 */

        /* g_rgb_pause=1 时停在当前颜色不切换（KEY1 暂停/恢复七彩循环） */
        if (g_rgb_pause == 0U) {
            idx++;
            if (idx >= 7U) {
                idx = 0U;
            }
        }

        /* 阻塞 500ms 让出 CPU：到点后切换下一色，实现精准 500ms 闪烁 */
        vTaskDelay(pdMS_TO_TICKS(RGB_HOLD_MS));
    }
}
