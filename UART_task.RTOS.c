/**
  ******************************************************************************
  * @file    User/UART_task.c
  * @brief   UART 任务：串口回显 + 打印 DHT11 任务送来的温湿度
  *
  * 【FreeRTOS 移植关键改动点 5】
  *   裸机版：DHT11 读完后 main 直接调用 USART1_SendStr() 打印（读+打耦合在一起）。
  *   RTOS 版：UART 成为独立任务，独占串口发送；
  *             DHT11 任务只管采集，通过队列 g_dht_queue 把数据交给 UART 任务打印。
  *             「采集」与「打印」解耦，符合单职责原则。
  *
  *   串口底层用寄存器直操（本工程未把 stm32f10x_usart.c 加入编译）。
  ******************************************************************************
  */
#include "UART_task.h"
#include "rtos_task.h"

void UART_Init(void)
{
    /* 使能 GPIOA、AFIO、USART1 时钟 */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN | RCC_APB2ENR_USART1EN;

    /* PA9(TX): 复用推挽 50MHz -> CNF=10 MODE=11 = 0xB，CRH bits[7:4] */
    GPIOA->CRH &= ~(0xFUL << 4);
    GPIOA->CRH |=  (0xBUL << 4);

    /* PA10(RX): 浮空输入 -> CNF=01 MODE=00 = 0x4，CRH bits[11:8] */
    GPIOA->CRH &= ~(0xFUL << 8);
    GPIOA->CRH |=  (0x4UL << 8);

    USART1->BRR = UART_BRR_VALUE;
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;   /* UE+TE+RE */
}

void UART_SendByte(uint8_t b)
{
    while ((USART1->SR & USART_SR_TXE) == 0U) {
    }
    USART1->DR = b;
}

void UART_SendStr(const char *s)
{
    while (*s) {
        UART_SendByte((uint8_t)*s++);
    }
}

void UART_SendNum(uint16_t n)
{
    uint8_t digits[5];
    uint8_t cnt = 0U;

    if (n == 0U) {
        UART_SendByte('0');
        return;
    }
    while (n > 0U) {
        digits[cnt++] = (uint8_t)(n % 10U);
        n /= 10U;
    }
    while (cnt > 0U) {
        UART_SendByte((uint8_t)('0' + digits[--cnt]));
    }
}

/**
  * @brief  UART 任务入口
  */
void UART_Task(void *arg)
{
    DHT_Msg_t msg;

    (void)arg;

    /* 开机横幅（整合版：七彩灯 + 温湿度 + 串口回显 + 命令控制） */
    UART_SendStr("\r\n==== FreeRTOS ALL-IN-ONE: RGB + DHT11 + UART CMD ====\r\n");
    UART_SendStr("RGB 7-color blink 500ms | Temp/Humi every 2s | 115200 8N1\r\n");
    UART_SendStr("CMD: 1=LED ON  2=LED OFF  3=BEEP ON  4=BEEP OFF  0=RGB CYCLE\r\n");
    UART_SendStr("Other char = echo. KEY1 pause/resume RGB, KEY2 toggle BEEP.\r\n");

    for (;;) {
        /* 1) 等待 DHT11 任务送来的数据（最多阻塞 10ms，期间让出 CPU） */
        if (g_dht_queue != NULL &&
            xQueueReceive(g_dht_queue, &msg, pdMS_TO_TICKS(10U)) == pdTRUE) {
            UART_SendStr("Temp:");
            UART_SendNum(msg.temp);
            UART_SendStr("C Humi:");
            UART_SendNum(msg.humi);
            UART_SendStr("%\r\n");
        }

        /* 2) 串口命令解析 + 回显（收到字符立即处理） */
        if ((USART1->SR & USART_SR_RXNE) != 0U) {
            uint8_t ch = (uint8_t)USART1->DR;        /* 读 DR 自动清 RXNE */

            switch (ch) {
                case '1':   /* 红灯亮：通知 RGB 任务 */
                    if (g_rgb_task_handle != NULL) {
                        xTaskNotify(g_rgb_task_handle, RGB_CMD_RED_ON, eSetValueWithOverwrite);
                    }
                    UART_SendStr("LED ON\r\n");
                    break;
                case '2':   /* 灯灭：通知 RGB 任务 */
                    if (g_rgb_task_handle != NULL) {
                        xTaskNotify(g_rgb_task_handle, RGB_CMD_ALL_OFF, eSetValueWithOverwrite);
                    }
                    UART_SendStr("LED OFF\r\n");
                    break;
                case '3':   /* 蜂鸣器响：通知 BEEP 任务 */
                    if (g_beep_task_handle != NULL) {
                        xTaskNotify(g_beep_task_handle, ACT_ON, eSetValueWithOverwrite);
                    }
                    UART_SendStr("BEEP ON\r\n");
                    break;
                case '4':   /* 蜂鸣器不响：通知 BEEP 任务 */
                    if (g_beep_task_handle != NULL) {
                        xTaskNotify(g_beep_task_handle, ACT_OFF, eSetValueWithOverwrite);
                    }
                    UART_SendStr("BEEP OFF\r\n");
                    break;
                case '0':   /* 恢复七彩循环 */
                    if (g_rgb_task_handle != NULL) {
                        xTaskNotify(g_rgb_task_handle, RGB_CMD_RESUME, eSetValueWithOverwrite);
                    }
                    UART_SendStr("RGB CYCLE\r\n");
                    break;
                default:    /* 其他字符：原样回显 */
                    UART_SendByte(ch);
                    break;
            }
        }
    }
}
