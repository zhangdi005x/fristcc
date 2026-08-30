/*
 * \file  main.c
 * \brief PPG 信号采集系统 - FreeRTOS 多任务架构
 *
 * 功能：
 * - 100Hz 采集双路 AFE4404 PPG 数据并通过 USART1 发送到 BLE 模块
 * - 接收 BLE 模块返回的心率、血氧、血压数据
 * - LCD 显示健康参数
 *
 * FreeRTOS 任务架构：
 * - Task PPG采集 (优先级3): 100Hz 定时读取 AFE4404 数据并发送
 * - Task BLE通信 (优先级2): 处理 USART1 接收的健康参数
 * - Task LCD显示 (优先级1): 增量刷新 LCD 显示
 */

#include "gd32g5x3.h"
#include "gd32g5x3_init.h"
#include "gd32g5x3_it.h"
#include "AFE4404.h"
#include "lcd.h"
#include "pic.h"
#include "lcdfont.h"
#include "lcd_init.h"
#include "delay.h"

/* FreeRTOS 头文件 */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

#include <string.h>
#include <stdio.h>
#include <stdarg.h>

/* ========================================================================== */
/*                              宏定义                                        */
/* ========================================================================== */

#define USART1_RX_BUF_SIZE      64

/* 任务栈大小 (words) */
#define TASK_PPG_STACK_SIZE     256
#define TASK_BLE_STACK_SIZE     256
#define TASK_LCD_STACK_SIZE     256

/* 任务优先级 */
#define TASK_PPG_PRIORITY       3
#define TASK_BLE_PRIORITY       2
#define TASK_LCD_PRIORITY       1

/* ========================================================================== */
/*                              类型定义                                      */
/* ========================================================================== */

/* 健康数据结构 */
typedef struct {
    uint16_t hr;        /* 心率 (bpm) */
    uint16_t spo2;      /* 血氧 (%) */
    uint16_t high_bp;   /* 收缩压 (mmHg) */
    uint16_t low_bp;    /* 舒张压 (mmHg) */
} health_data_t;

/* ========================================================================== */
/*                              全局变量                                      */
/* ========================================================================== */

/* AFE4404 采样数据 */
afe4404_sample_data_t afe1_ppg, afe2_ppg;

/* USART1 接收缓冲区 */
static uint8_t usart1_rx_buf[USART1_RX_BUF_SIZE];
static volatile uint8_t usart1_rx_index = 0;
static volatile uint8_t usart1_rx_complete = 0;

/* 显示数据 */
static volatile uint16_t hr_val = 0;
static volatile uint16_t spo2_val = 0;
static volatile uint16_t high_bp_val = 0;
static volatile uint16_t low_bp_val = 0;

/* FreeRTOS 任务句柄 */
TaskHandle_t xTaskPPG = NULL;
static TaskHandle_t xTaskBLE = NULL;
static TaskHandle_t xTaskLCD = NULL;

/* FreeRTOS 队列 */
static QueueHandle_t xQueueHealthData = NULL;

/* ========================================================================== */
/*                              中断处理                                      */
/* ========================================================================== */

/**
 * @brief USART1 接收中断处理函数
 */
void USART1_IRQHandler(void)
{
    if (usart_interrupt_flag_get(USART1, USART_INT_FLAG_RBNE) == SET)
    {
        uint8_t data = usart_data_receive(USART1);

        if (usart1_rx_complete == 0)
        {
            usart1_rx_buf[usart1_rx_index++] = data;

            if (data == '\n' || usart1_rx_index >= USART1_RX_BUF_SIZE - 1)
            {
                usart1_rx_buf[usart1_rx_index] = '\0';
                usart1_rx_complete = 1;
                usart1_rx_index = 0;
            }
        }
    }
}

/* ========================================================================== */
/*                              工具函数                                      */
/* ========================================================================== */

/**
 * @brief USART0 发送字符串 (调试用)
 */
void USART0_SendString(const char *str)
{
    while (*str) {
        while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET);
        usart_data_transmit(USART0, (uint8_t)*str++);
    }
}

/**
 * @brief USART0 格式化输出 (调试用)
 */
void USART0_Printf(const char *fmt, ...)
{
    char buf[128];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    USART0_SendString(buf);
}

/**
 * @brief USART1 发送字符串
 */
void USART1_SendString(const char *str)
{
    while (*str) {
        while (usart_flag_get(USART1, USART_FLAG_TBE) == RESET);
        usart_data_transmit(USART1, (uint8_t)*str++);
    }
}

/**
 * @brief USART1 格式化输出
 */
void USART1_Printf(const char *fmt, ...)
{
    char buf[128];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    USART1_SendString(buf);
}

/**
 * @brief printf 重定向到 USART0
 */
int fputc(int ch, FILE *f)
{
    usart_data_transmit(USART0, (uint8_t)ch);
    while (RESET == usart_flag_get(USART0, USART_FLAG_TBE));
    return ch;
}

/**
 * @brief 高效刷新 16x16 数字显示
 */
void LCD_ShowValue16(uint16_t x, uint16_t y, uint16_t val, uint16_t color)
{
    char buf[8];
    sprintf(buf, "%3u", val);

    LCD_Address_Set(x, y, x + 23, y + 15);
    LCD_CS_LOW();
    LCD_DC_HIGH();

    for (uint8_t row = 0; row < 16; row++)
    {
        for (uint8_t c = 0; c < 3; c++)
        {
            uint8_t char_row_data = ascii_1608[buf[c] - ' '][row];
            for (uint8_t bit = 0; bit < 8; bit++)
            {
                uint16_t pixel_color = (char_row_data & 0x01) ? color : WHITE;
                SPI_SendByte(pixel_color >> 8);
                SPI_SendByte(pixel_color & 0xFF);
                char_row_data >>= 1;
            }
        }
    }
    LCD_CS_HIGH();
}

/**
 * @brief LCD 静态界面初始化
 */
static void LCD_DrawStaticUI(void)
{
    LCD_Fill(0, 0, LCD_W - 1, LCD_H - 1, WHITE);

    /* 第一行：心率 */
    LCD_ShowChinese24x24(0, 5, "心率", BLACK, WHITE, 24, 0);
    LCD_ShowString(48, 6, ":", BLACK, WHITE, 16, 0);
    LCD_ShowString(96, 6, "bpm", RED, WHITE, 16, 0);

    /* 第二行：血氧 */
    LCD_ShowChinese24x24(0, 34, "血氧", BLACK, WHITE, 24, 0);
    LCD_ShowString(48, 35, ":", BLACK, WHITE, 16, 0);
    LCD_ShowString(96, 35, "%", RED, WHITE, 16, 0);

    /* 第三行：收缩压 */
    LCD_ShowChinese24x24(0, 63, "收缩压", BLACK, WHITE, 24, 0);
    LCD_ShowString(48, 64, ":", BLACK, WHITE, 16, 0);
    LCD_ShowString(96, 64, "mmHg", RED, WHITE, 16, 0);

    /* 第四行：舒张压 */
    LCD_ShowChinese24x24(0, 92, "舒张压", BLACK, WHITE, 24, 0);
    LCD_ShowString(48, 93, ":", BLACK, WHITE, 16, 0);
    LCD_ShowString(96, 93, "mmHg", RED, WHITE, 16, 0);

    /* 第五行：睡眠结果（预留） */
    LCD_ShowChinese24x24(0, 121, "睡眠结果", BLACK, WHITE, 24, 0);
    LCD_ShowString(96, 122, ":", BLACK, WHITE, 16, 0);
}

/* ========================================================================== */
/*                              FreeRTOS 任务                                 */
/* ========================================================================== */

/**
 * @brief PPG 采集任务
 *        优先级 3，100Hz 读取双路 AFE4404 数据并发送到 BLE 模块
 */
void vTaskPPG采集(void *pvParameters)
{
    (void)pvParameters;

    USART0_Printf("Task PPG started\r\n");

    /* 等待系统稳定 */
    vTaskDelay(pdMS_TO_TICKS(100));

    while (1)
    {
        /* 等待 TIMER2 中断通知 */
        if (ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(20)) > 0)
        {
            /* 读取 AFE4404 采样数据 */
            afe4404_get_sample_data(&afe1_ppg, 1);
            afe4404_get_sample_data(&afe2_ppg, 2);

            /* 通过 USART1 发送到 BLE 模块 */
            USART1_Printf("%d,%d\r\n", afe1_ppg.led_val[2], afe2_ppg.led_val[2]);
        }
    }
}

/**
 * @brief BLE 通信任务
 *        优先级 2，处理 USART1 接收的健康参数
 */
void vTaskBLE通信(void *pvParameters)
{
    (void)pvParameters;

    health_data_t health_data;

    USART0_Printf("Task BLE started\r\n");

    while (1)
    {
        /* 等待 USART1 接收完成 */
        if (usart1_rx_complete)
        {
            usart1_rx_complete = 0;

            /* 调试输出 */
            USART0_Printf("BLE_RX: %s\r\n", usart1_rx_buf);

            int h, s, hp, lp;
            /* 解析格式："心率,0,收缩压,舒张压" 如 "84,0,113,70" */
            if (sscanf((const char *)usart1_rx_buf, "%d,%d,%d,%d", &h, &s, &hp, &lp) == 4)
            {
                /* 数据变化时发送到队列 */
                if (hr_val != h || spo2_val != s || high_bp_val != hp || low_bp_val != lp)
                {
                    hr_val = h;
                    spo2_val = s;
                    high_bp_val = hp;
                    low_bp_val = lp;

                    health_data.hr = h;
                    health_data.spo2 = s;
                    health_data.high_bp = hp;
                    health_data.low_bp = lp;

                    /* 发送到 LCD 显示队列 */
                    xQueueSend(xQueueHealthData, &health_data, pdMS_TO_TICKS(10));
                }
            }
        }

        /* 短延时避免忙等待 */
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

/**
 * @brief LCD 显示任务
 *        优先级 1，增量刷新 LCD 显示
 */
void vTaskLCD显示(void *pvParameters)
{
    (void)pvParameters;

    health_data_t health_data;
    uint8_t update_index = 0;

    USART0_Printf("Task LCD started\r\n");

    while (1)
    {
        /* 等待队列数据 */
        if (xQueueReceive(xQueueHealthData, &health_data, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            /* 触发增量刷新 */
            update_index = 4;
        }

        /* 增量刷新 LCD */
        if (update_index > 0)
        {
            switch (update_index)
            {
                case 4: LCD_ShowValue16(64, 93, low_bp_val, BLACK);  break;
                case 3: LCD_ShowValue16(64, 64, high_bp_val, BLACK); break;
                case 2: LCD_ShowValue16(64, 35, spo2_val, BLACK);    break;
                case 1: LCD_ShowValue16(64, 6,  hr_val, BLACK);      break;
            }
            update_index--;

            /* 每次刷新间隔，避免阻塞 */
            vTaskDelay(pdMS_TO_TICKS(10));
        }
    }
}

/* ========================================================================== */
/*                              FreeRTOS 钩子函数                             */
/* ========================================================================== */

/**
 * @brief 堆空间分配失败钩子函数
 */
void vApplicationMallocFailedHook(void)
{
    USART0_Printf("ERROR: Malloc Failed!\r\n");
    taskDISABLE_INTERRUPTS();
    for (;;);
}

/**
 * @brief 栈溢出检测钩子函数
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    USART0_Printf("ERROR: Stack Overflow [%s]!\r\n", pcTaskName);
    taskDISABLE_INTERRUPTS();
    for (;;);
}

/* ========================================================================== */
/*                              主函数                                        */
/* ========================================================================== */

int main(void)
{
    BaseType_t xReturn;

    /* 1. 系统核心初始化 */
    msd_system_init();
    msd_clock_init();
    msd_gpio_init();

    /* 2. 初始化调试串口 (必须最先初始化) */
    msd_usart0_init();

    /* 3. 初始化延时函数 */
    delay_init();

    /* 4. 输出启动信息 */
    USART0_Printf("\r\n========================================\r\n");
    USART0_Printf("GD32G553 PPG System Starting...\r\n");
    USART0_Printf("SystemCoreClock = %d Hz\r\n", SystemCoreClock);
    USART0_Printf("========================================\r\n");

    /* 5. 初始化外设 */
    msd_timer2_init();
    USART0_Printf("[1/4] TIMER2 OK\r\n");

    msd_usart1_init();
    USART0_Printf("[2/4] USART1 OK\r\n");

    LCD_Init();
    USART0_Printf("[3/4] LCD OK\r\n");

    /* 6. AFE4404 初始化 */
    afe4404_init(1);
    afe4404_set_led3_curr(60, 1);
    delay_ms(50);
    afe4404_init(2);
    afe4404_set_led3_curr(60, 2);
    delay_ms(50);
    USART0_Printf("[4/4] AFE4404 OK\r\n");

    /* 7. 绘制 LCD 静态界面 */
    LCD_DrawStaticUI();
    USART0_Printf("LCD UI Drawn\r\n");

    /* 8. 创建 FreeRTOS 队列 */
    xQueueHealthData = xQueueCreate(4, sizeof(health_data_t));
    if (xQueueHealthData == NULL)
    {
        USART0_Printf("ERROR: Queue create failed!\r\n");
        while (1);
    }

    /* 9. 创建 FreeRTOS 任务 */
    xReturn = xTaskCreate(vTaskPPG采集, "PPG", TASK_PPG_STACK_SIZE, NULL, TASK_PPG_PRIORITY, &xTaskPPG);
    if (xReturn != pdPASS) { USART0_Printf("ERROR: PPG task!\r\n"); while (1); }

    xReturn = xTaskCreate(vTaskBLE通信, "BLE", TASK_BLE_STACK_SIZE, NULL, TASK_BLE_PRIORITY, &xTaskBLE);
    if (xReturn != pdPASS) { USART0_Printf("ERROR: BLE task!\r\n"); while (1); }

    xReturn = xTaskCreate(vTaskLCD显示, "LCD", TASK_LCD_STACK_SIZE, NULL, TASK_LCD_PRIORITY, &xTaskLCD);
    if (xReturn != pdPASS) { USART0_Printf("ERROR: LCD task!\r\n"); while (1); }

    USART0_Printf("All tasks created. Starting scheduler...\r\n");
    USART0_Printf("========================================\r\n");

    /* 10. 启动 FreeRTOS 调度器 */
    vTaskStartScheduler();

    /* 不应到达此处 */
    while (1);
}
