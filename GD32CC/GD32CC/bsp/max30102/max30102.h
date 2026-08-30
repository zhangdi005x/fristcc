#ifndef __MAX30102_H
#define __MAX30102_H

#include "gd32f30x.h"
#include "systick.h"

#ifdef __cplusplus
extern "C" {
#endif

/*============================ 硬件引脚定义 ============================*/
#define MAX30102_IIC_PORT           GPIOB
#define MAX30102_IIC_SCL_PIN        GPIO_PIN_6      // PB6 -> SCL
#define MAX30102_IIC_SDA_PIN        GPIO_PIN_7      // PB7 -> SDA

#define MAX30102_INT_PORT           GPIOA
#define MAX30102_INT_PIN            GPIO_PIN_1      // PA1 -> INT

#define MAX30102_READ_INT()         gpio_input_bit_get(MAX30102_INT_PORT, MAX30102_INT_PIN)

/*============================ I2C 地址 ============================*/
#define MAX30102_WR_ADDR            0xAE
#define MAX30102_RD_ADDR            0xAF

/*============================ 寄存器地址 ============================*/
#define REG_INTR_STATUS_1   0x00
#define REG_INTR_STATUS_2   0x01
#define REG_INTR_ENABLE_1   0x02
#define REG_INTR_ENABLE_2   0x03
#define REG_FIFO_WR_PTR     0x04
#define REG_OVF_COUNTER     0x05
#define REG_FIFO_RD_PTR     0x06
#define REG_FIFO_DATA       0x07
#define REG_FIFO_CONFIG     0x08
#define REG_MODE_CONFIG     0x09
#define REG_SPO2_CONFIG     0x0A
#define REG_LED1_PA         0x0C
#define REG_LED2_PA         0x0D
#define REG_PILOT_PA        0x10
#define REG_TEMP_INTR       0x1F
#define REG_TEMP_FRAC       0x20
#define REG_TEMP_CONFIG     0x21
#define REG_REV_ID          0xFE
#define REG_PART_ID         0xFF

/*============================ 函数声明 ============================*/
void MAX30102_GPIO_Init(void);
void MAX30102_I2C_Init(void);
uint8_t MAX30102_WriteReg(uint8_t reg, uint8_t value);
uint8_t MAX30102_ReadReg(uint8_t reg);
void MAX30102_ReadFIFO(uint32_t *red, uint32_t *ir);
void MAX30102_Reset(void);
void MAX30102_Init(void);
uint8_t MAX30102_GetPartID(void);

#ifdef __cplusplus
}
#endif

#endif /* __MAX30102_H */
