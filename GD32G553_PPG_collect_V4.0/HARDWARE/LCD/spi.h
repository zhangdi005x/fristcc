#ifndef __SPI_H
#define __SPI_H

#include "gd32g5x3.h"

// ========== 引脚定义（请根据硬件连接修改） ==========
#define LCD_SCK_PORT        GPIOC
#define LCD_SCK_PIN         GPIO_PIN_6

#define LCD_MOSI_PORT       GPIOB
#define LCD_MOSI_PIN        GPIO_PIN_15

#define LCD_RES_PORT        GPIOB
#define LCD_RES_PIN         GPIO_PIN_13

#define LCD_DC_PORT         GPIOB
#define LCD_DC_PIN          GPIO_PIN_14

#define LCD_CS_PORT         GPIOA
#define LCD_CS_PIN          GPIO_PIN_8

#define LCD_BLK_PORT        GPIOB
#define LCD_BLK_PIN         GPIO_PIN_12
// =================================================

/* 引脚操作宏（原子操作） */
#define LCD_SCK_HIGH()      gpio_bit_set(LCD_SCK_PORT, LCD_SCK_PIN)
#define LCD_SCK_LOW()       gpio_bit_reset(LCD_SCK_PORT, LCD_SCK_PIN)
#define LCD_MOSI_HIGH()     gpio_bit_set(LCD_MOSI_PORT, LCD_MOSI_PIN)
#define LCD_MOSI_LOW()      gpio_bit_reset(LCD_MOSI_PORT, LCD_MOSI_PIN)
#define LCD_RES_HIGH()      gpio_bit_set(LCD_RES_PORT, LCD_RES_PIN)
#define LCD_RES_LOW()       gpio_bit_reset(LCD_RES_PORT, LCD_RES_PIN)
#define LCD_DC_HIGH()       gpio_bit_set(LCD_DC_PORT, LCD_DC_PIN)
#define LCD_DC_LOW()        gpio_bit_reset(LCD_DC_PORT, LCD_DC_PIN)
#define LCD_CS_HIGH()       gpio_bit_set(LCD_CS_PORT, LCD_CS_PIN)
#define LCD_CS_LOW()        gpio_bit_reset(LCD_CS_PORT, LCD_CS_PIN)
#define LCD_BLK_HIGH()      gpio_bit_set(LCD_BLK_PORT, LCD_BLK_PIN)
#define LCD_BLK_LOW()       gpio_bit_reset(LCD_BLK_PORT, LCD_BLK_PIN)

/* ---------- 函数声明 ---------- */
void LCD_GPIO_Init(void);           // 初始化 GPIO 及硬件复位
void LCD_WR_REG(uint8_t reg);      // 写命令
void LCD_WR_DATA8(uint8_t dat);    // 写 8 位数据
void LCD_WR_DATA(uint16_t dat);    // 写 16 位数据（连续发高、低字节）

void SPI_SendByte(uint8_t data);   // 软件 SPI 发送一个字节（供显存连续写入时使用）

#endif /* __SPI_H */