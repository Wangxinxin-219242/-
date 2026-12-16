/*
 * FreeRTOS Kernel V10.5.1 配置头文件
 * ----------------------------------------------------------------------------
 * 目标板  : 野火「指南者」STM32F103ZET6 (Cortex-M3, 72MHz, 512K Flash / 64K RAM)
 * 编译器  : Keil MDK V5.43a / AC6 (armclang V6.24)
 * 调度策略: 固定优先级 + 抢占式 + 同优先级时间片轮转
 * 时基    : SysTick, configTICK_RATE_HZ=100 -> 1 tick = 10ms (默认时间片)
 *
 * 组件来源与许可:
 *   FreeRTOS Kernel V10.5.1, Copyright (C) 2020 Amazon.com, Inc. or its affiliates.
 *   采用 MIT License 开源协议, 允许商用 (详见本目录 LICENSE.md)。
 *   源码: https://github.com/FreeRTOS/FreeRTOS-Kernel
 * ----------------------------------------------------------------------------
 */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include "stm32f10x.h"

/* 让 SystemCoreClock 进入本文件, 供 configCPU_CLOCK_HZ 使用 */
extern uint32_t SystemCoreClock;

/* ------------ 调度器核心配置 ------------ */
#define configUSE_PREEMPTION                    1      /* 1=抢占式调度 */
#define configUSE_TIME_SLICING                  1      /* 1=同优先级时间片轮转 */
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configUSE_16_BIT_TICKS                  0      /* Cortex-M3 用 32 位 tick */
#define configIDLE_SHOULD_YIELD                 1      /* 空闲任务主动让出 CPU */

/* ------------ 时钟与节拍 ------------ */
#define configCPU_CLOCK_HZ                      ( SystemCoreClock )  /* 72MHz */
#define configTICK_RATE_HZ                      ( 100U )             /* 100Hz -> 10ms 时间片 */

/* ------------ 任务与内存 ------------ */
#define configMAX_PRIORITIES                    ( 5U )               /* 可用优先级 0~4 */
#define configMINIMAL_STACK_SIZE                ( (uint16_t)128 )    /* 空闲任务栈(字) */
#define configTOTAL_HEAP_SIZE                   ( (size_t)( 12 * 1024 ) ) /* heap_4 动态内存池 */
#define configMAX_TASK_NAME_LEN                 ( 16U )
#define configUSE_TRACE_FACILITY                0
#define configUSE_STATS_FORMATTING_FUNCTIONS    0

/* ------------ 功能模块开关（按需裁剪，省 Flash/RAM） ------------ */
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configUSE_TASK_NOTIFICATIONS            1      /* 任务通知: 本工程按键/命令控制用到 */
#define configQUEUE_REGISTRY_SIZE               0
#define configUSE_QUEUE_SETS                    0
#define configSUPPORT_DYNAMIC_ALLOCATION        1      /* 动态创建任务/队列 */
#define configSUPPORT_STATIC_ALLOCATION         0

/* ------------ 需要编译进内核的 API（默认多数为 0，用到必须置 1） ------------ */
#define INCLUDE_vTaskDelete                     1      /* App_Task 创建完子任务后删除自身 */
#define INCLUDE_vTaskDelay                      1      /* 各任务用 vTaskDelay 主动让出 CPU */
#define INCLUDE_vTaskSuspend                    0
#define INCLUDE_vTaskPrioritySet                0
#define INCLUDE_xTaskDelayUntil                 0

/* ------------ 钩子函数 ------------ */
#define configCHECK_FOR_STACK_OVERFLOW          0      /* 教学示例关闭，需要可置 1 并实现钩子 */
#define configUSE_MALLOC_FAILED_HOOK            0

/* ------------ 软件定时器 ------------ */
#define configUSE_TIMERS                        0      /* 未用定时器, 关闭省资源 */
#define configTIMER_TASK_PRIORITY               ( configMAX_PRIORITIES - 1 )
#define configTIMER_QUEUE_LENGTH                5
#define configTIMER_TASK_STACK_DEPTH            configMINIMAL_STACK_SIZE

/* ------------ 中断优先级（Cortex-M3, 4 位优先级, PRIMASK=__NVIC_PRIO_BITS=4） ------------ */
#define configPRIO_BITS                         4
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY         0x0f
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY   5

#define configKERNEL_INTERRUPT_PRIORITY \
    ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )

/* ------------ 中断向量名映射 ------------
 * 移植层 port.c 定义 vPortSVCHandler / xPortPendSVHandler / xPortSysTickHandler,
 * 这里把它们映射到启动文件向量表中的名字, 这样内核接管这三个异常。
 * 注意: stm32f10x_it.c 里对应的空函数必须注释掉, 否则重复定义!
 */
#define vPortSVCHandler        SVC_Handler
#define xPortPendSVHandler     PendSV_Handler
#define xPortSysTickHandler    SysTick_Handler

/* 可选: 断言 */
#define configASSERT( x )     if( ( x ) == 0 ) { taskDISABLE_INTERRUPTS(); for( ;; ); }

#endif /* FREERTOS_CONFIG_H */
