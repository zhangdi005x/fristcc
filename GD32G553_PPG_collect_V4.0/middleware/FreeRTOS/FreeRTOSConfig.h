/*
 * FreeRTOS 配置文件 - GD32G553 (Cortex-M33, 64MHz)
 * 适用于 PPG 信号采集系统
 */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/*-----------------------------------------------------------
 * 应用程序特定定义
 *----------------------------------------------------------*/

/* 系统时钟配置 */
#define configCPU_CLOCK_HZ                      ( 64000000UL )  /* 64MHz 系统时钟 */

/* Cortex-M33 配置 */
#define configPRIO_BITS                         4   /* NVIC 4位优先级 */

/* 最低和最高可管理中断优先级 */
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY         15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY    5

/* 内核中断优先级（必须为最低） */
#define configKERNEL_INTERRUPT_PRIORITY         ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY    ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )

/*-----------------------------------------------------------
 * 调度器配置
 *----------------------------------------------------------*/
#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configMAX_PRIORITIES                    5
#define configMINIMAL_STACK_SIZE                128     /* words (512 bytes) */
#define configMAX_TASK_NAME_LEN                 16
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES   3

/*-----------------------------------------------------------
 * 内存管理配置
 *----------------------------------------------------------*/
#define configSUPPORT_STATIC_ALLOCATION         0
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configTOTAL_HEAP_SIZE                   ( (size_t) (48 * 1024) )  /* 48KB 堆空间 */
#define configAPPLICATION_ALLOCATED_HEAP        0

/*-----------------------------------------------------------
 * 钩子函数配置
 *----------------------------------------------------------*/
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configCHECK_FOR_STACK_OVERFLOW          2   /* 方法2：同时检查堆栈指针和高水位标记 */
#define configUSE_MALLOC_FAILED_HOOK            1
#define configUSE_DAEMON_TASK_STARTUP_HOOK      0

/*-----------------------------------------------------------
 * 运行时统计配置
 *----------------------------------------------------------*/
#define configGENERATE_RUN_TIME_STATS           0
#define configUSE_TRACE_FACILITY                0
#define configUSE_STATS_FORMATTING_FUNCTIONS    0

/*-----------------------------------------------------------
 * 协程和软件定时器配置
 *----------------------------------------------------------*/
#define configUSE_CO_ROUTINES                   0
#define configUSE_TIMERS                        1
#define configTIMER_TASK_PRIORITY               3
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            configMINIMAL_STACK_SIZE

/*-----------------------------------------------------------
 * API 函数包含配置
 *----------------------------------------------------------*/
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskCleanUpResources           0
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTimerPendFunctionCall          1
#define INCLUDE_xQueueGetMutexHolder            1
#define INCLUDE_uxTaskGetStackHighWaterMark     1
#define INCLUDE_eTaskGetState                   1

/*-----------------------------------------------------------
 * Cortex-M33 特定配置
 *----------------------------------------------------------*/
#define configENABLE_FPU                        1   /* 启用 FPU 上下文保存 */
#define configENABLE_MPU                        0   /* 禁用 MPU（简化配置） */
#define configENABLE_TRUSTZONE                  0   /* 禁用 TrustZone（NTZ 模式） */

/*-----------------------------------------------------------
 * 断言配置（调试用）
 *----------------------------------------------------------*/
#define configASSERT( x ) if( ( x ) == 0 ) { taskDISABLE_INTERRUPTS(); for( ;; ); }

/*-----------------------------------------------------------
 * 外设寄存器定义（用于 FreeRTOS 移植）
 *----------------------------------------------------------*/
#define configSYSTICK_CLOCK_HZ                  ( 64000000UL )  /* SysTick 时钟 = HCLK */
#define configTICK_RATE_HZ                      ( (TickType_t) 1000 )  /* 1ms tick */

#endif /* FREERTOS_CONFIG_H */
