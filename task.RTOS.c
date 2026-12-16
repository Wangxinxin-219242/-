/**
  ******************************************************************************
  * @file    User/task.c
  * @brief   硬件统一初始化 + 主任务(App_Task) + 5 个业务子任务的创建
  *
  * 【整合版】把此前所有功能合并到同一个 FreeRTOS 工程：
  *   1) RGB 七彩灯（PB5/PB0/PB1，每 500ms 一色循环）——RGB_Task
  *   2) 蜂鸣器（PA8）——BEEP_Task
  *   3) 按键（KEY1 暂停/恢复七彩灯，KEY2 切蜂鸣器）——KEY_Task
  *   4) 串口回显 + 温湿度打印 + 命令控制(1灯亮/2灯灭/3蜂鸣器响/4停/0循环)——UART_Task
  *   5) DHT11 温湿度采集（PE6）——DHT11_Task
  *   全部同优先级，时间片 10ms 轮转，各任务靠 vTaskDelay/阻塞 IPC 让出 CPU。
  ******************************************************************************
  */
#include "rtos_task.h"
#include "RGB_task.h"
#include "BEEP_task.h"
#include "KEY_task.h"
#include "UART_task.h"
#include "DHT11_task.h"

/* ---------------- 全局对象定义 ---------------- */
TaskHandle_t  g_rgb_task_handle  = NULL;
TaskHandle_t  g_beep_task_handle = NULL;
QueueHandle_t g_dht_queue        = NULL;
volatile uint8_t g_rgb_pause     = 0U;   /* RGB 七彩循环暂停标志（KEY1 控制） */

/**
  * @brief  统一初始化所有硬件外设（不含内核相关）
  *         main() 只调用本函数一次，然后创建主任务。
  */
void BSP_Init(void)
{
    RGB_GPIO_Config();      /* RGB = PB5(R)/PB0(G)/PB1(B)，共阳低电平亮 */
    BEEP_GPIO_Config();     /* BEEP = PA8（高电平响）      */
    KEY_GPIO_Config();      /* KEY1 = PA0, KEY2 = PC13     */
    UART_Init();            /* USART1 PA9/PA10, 115200 8N1 */
    DHT11_Init();           /* DHT11 DATA = PE6            */
}

/**
  * @brief  创建 5 个业务子任务（全部同等优先级）
  */
void CreateTasks(void)
{
    /* 创建 DHT11 -> UART 的数据队列：深度 4，元素为 DHT_Msg_t */
    g_dht_queue = xQueueCreate(4U, sizeof(DHT_Msg_t));
    configASSERT(g_dht_queue != NULL);

    xTaskCreate(RGB_Task,   "RGB",   STK_SIZE_RGB,   NULL, TASK_PRIO_COMMON, &g_rgb_task_handle);
    xTaskCreate(BEEP_Task,  "BEEP",  STK_SIZE_BEEP,  NULL, TASK_PRIO_COMMON, &g_beep_task_handle);
    xTaskCreate(KEY_Task,   "KEY",   STK_SIZE_KEY,   NULL, TASK_PRIO_COMMON, NULL);
    xTaskCreate(UART_Task,  "UART",  STK_SIZE_UART,  NULL, TASK_PRIO_COMMON, NULL);
    xTaskCreate(DHT11_Task, "DHT11", STK_SIZE_DHT11, NULL, TASK_PRIO_COMMON, NULL);
}

/**
  * @brief  主任务：只负责创建业务子任务，随后删除自身
  */
void App_Task(void *arg)
{
    (void)arg;

    CreateTasks();              /* 创建 5 个业务子任务 */

    vTaskDelete(NULL);          /* 主任务使命完成，删除自身释放资源 */
}
