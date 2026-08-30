#ifndef __DELAY_H
#define __DELAY_H

#include "gd32g5x3.h"   // GD32 核心头文件
void delay_tick_handler(void);   // 在 delay.h 中声明
void delay_init(void);          // 初始化（可选）
void delay_us(uint32_t nus);    // 微秒延时
void delay_ms(uint32_t nms);    // 毫秒延时（支持更大范围）

#endif