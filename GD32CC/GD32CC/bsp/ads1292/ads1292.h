
/* ads1292.h — 修正版 */
#ifndef __ADS1292_H
#define __ADS1292_H

#include "gd32f30x.h"
#include <stdint.h>

/* ================================================================
 * 引脚定义
 * SCK  = PA5   MISO = PA6   MOSI = PA7
 * CS   = PB5   PWDN = PB0   START= PB1   DRDY = PB3(需关JTAG)
 * ================================================================ */
#define ADS_SCK_PORT    GPIOA
#define ADS_SCK_PIN     GPIO_PIN_5
#define ADS_MISO_PORT   GPIOA
#define ADS_MISO_PIN    GPIO_PIN_6
#define ADS_MOSI_PORT   GPIOA
#define ADS_MOSI_PIN    GPIO_PIN_7

#define ADS_CS_PORT     GPIOB
#define ADS_CS_PIN      GPIO_PIN_5
#define ADS_PWD_PORT    GPIOB
#define ADS_PWD_PIN     GPIO_PIN_0
#define ADS_START_PORT  GPIOB
#define ADS_START_PIN   GPIO_PIN_1
#define ADS_DRDY_PORT   GPIOB
#define ADS_DRDY_PIN    GPIO_PIN_3

/* ================================================================
 * GPIO 操作宏
 * ================================================================ */
#define SCK_H()     gpio_bit_set  (ADS_SCK_PORT,   ADS_SCK_PIN)
#define SCK_L()     gpio_bit_reset(ADS_SCK_PORT,   ADS_SCK_PIN)
#define MOSI_H()    gpio_bit_set  (ADS_MOSI_PORT,  ADS_MOSI_PIN)
#define MOSI_L()    gpio_bit_reset(ADS_MOSI_PORT,  ADS_MOSI_PIN)
#define MISO_RD()   gpio_input_bit_get(ADS_MISO_PORT, ADS_MISO_PIN)
#define CS_L()      gpio_bit_reset(ADS_CS_PORT,    ADS_CS_PIN)
#define CS_H()      gpio_bit_set  (ADS_CS_PORT,    ADS_CS_PIN)
#define PWD_L()     gpio_bit_reset(ADS_PWD_PORT,   ADS_PWD_PIN)
#define PWD_H()     gpio_bit_set  (ADS_PWD_PORT,   ADS_PWD_PIN)
#define START_L()   gpio_bit_reset(ADS_START_PORT, ADS_START_PIN)
#define START_H()   gpio_bit_set  (ADS_START_PORT, ADS_START_PIN)
#define DRDY_RD()   gpio_input_bit_get(ADS_DRDY_PORT, ADS_DRDY_PIN)

/* ================================================================
 * ADS1292 命令字节
 * ================================================================ */
#define CMD_WAKEUP  0x02
#define CMD_STANDBY 0x04
#define CMD_RESET   0x06
#define CMD_START   0x08
#define CMD_STOP    0x0A
#define CMD_RDATAC  0x10    /* 进入连续读模式 */
#define CMD_SDATAC  0x11    /* 退出连续读模式 */
#define CMD_RDATA   0x12    /* 单次读（不常用） */
#define CMD_RREG    0x20    /* 读寄存器 */
#define CMD_WREG    0x40    /* 写寄存器 */

/* ================================================================
 * 寄存器地址
 * ================================================================ */
#define REG_ID        0x00
#define REG_CONFIG1   0x01
#define REG_CONFIG2   0x02
#define REG_LOFF      0x03
#define REG_CH1SET    0x04
#define REG_CH2SET    0x05
#define REG_RLD_SENS  0x06
#define REG_LOFF_SENS 0x07
#define REG_LOFF_STAT 0x08
#define REG_RESP1     0x09
#define REG_RESP2     0x0A
#define REG_GPIO      0x0B

/* ================================================================
 * ADS1292 ID 期望值（用于验证通信是否正常）
 * ================================================================ */
#define ADS1292_ID_VAL   0x72   /* ADS1292  */
#define ADS1292R_ID_VAL  0x73   /* ADS1292R */

/* ================================================================
 * 数据缓冲（9字节：3状态 + CH1×3 + CH2×3）
 * ================================================================ */
extern volatile uint8_t ads_buf[9];

/* ================================================================
 * 函数声明
 * ================================================================ */
void    ecg_gpio_init(void);
void    ecg_spi_write(uint8_t dat);
uint8_t ecg_spi_read(void);
void    ecg_send_cmd_direct(uint8_t cmd);   /* 不操作CS，用于RDATAC中插入命令 */
void    ecg_write_cmd(uint8_t cmd);
void    ecg_write_reg(uint8_t reg, uint8_t val);
uint8_t ecg_read_reg(uint8_t reg);
void    ecg_read_data(uint8_t *buf);
int32_t ecg_ch1(const uint8_t *buf);
int32_t ecg_ch2(const uint8_t *buf);
void    ecg_init(void);
void    uart_hex(uint8_t v);
void    uart_s32(int32_t n);

#endif /* __ADS1292_H */
