/*
    \file    delay.c
    \brief   基于 DWT 的精准延时（不依赖 SysTick，无中断冲突）
             适用于 GD32G5x3 系列，主频 64MHz
*/

#include "delay.h"
#include "gd32g5x3.h"

static uint32_t fac_us = 0;

/*!
    \brief      初始化延时函数
    \note       使能 DWT 计数器，获取 CPU 主频每微秒周期数
*/
void delay_init(void)
{
    /* 使能 DWT 调试组件 */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    /* 复位 DWT 计数器 */
    DWT->CYCCNT = 0;
    /* 使能 DWT 计数器 */
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    /* 计算每微秒所需周期数 */
    fac_us = SystemCoreClock / 1000000;
}

/*!
    \brief      微秒级延时
    \param[in]  nus: 微秒数
*/
void delay_us(uint32_t nus)
{
    uint32_t ticks = nus * fac_us;          // 总周期数
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < ticks);
}

/*!
    \brief      毫秒级延时
    \param[in]  nms: 毫秒数
*/
void delay_ms(uint32_t nms)
{
    while (nms--) {
        delay_us(1000);
    }
}