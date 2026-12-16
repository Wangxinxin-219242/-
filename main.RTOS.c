/**
  ******************************************************************************
  * @file    User/main.c
  * @brief   FreeRTOS 版主程序：只做硬件初始化 + 创建主任务 + 启动调度器
  *
  * 【FreeRTOS 移植关键改动点 6 —— main.c 瘦身】
  *   裸机版：main() 里初始化外设后进 while(1) 大循环轮询所有功能。
  *   RTOS 版：main() 只有三件事：
  *             1) BSP_Init()       初始化硬件
  *             2) xTaskCreate()    创建主任务 App_Task
  *             3) vTaskStartScheduler() 启动调度器（之后永不返回）
  *             所有业务逻辑都在各自任务里，main 里没有 while(1) 大循环。
  ******************************************************************************
  */
#include "stm32f10x.h"
#include "rtos_task.h"

int main(void)
{
    /* 1) 硬件初始化（集中到 BSP_Init，由各任务模块提供） */
    BSP_Init();

    /* 2) 创建主任务：它负责再创建 5 个业务子任务 */
    xTaskCreate(App_Task,
                "App",
                STK_SIZE_APP,
                NULL,
                TASK_PRIO_COMMON,
                NULL);

    /* 3) 启动调度器：开始多任务调度，正常情况不会返回 */
    vTaskStartScheduler();

    /* 若返回，说明堆内存不足导致调度器启动失败，死循环等待看门狗/调试 */
    while (1) {
    }
}
