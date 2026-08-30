#ifndef __IIC_HAL_H
#define __IIC_HAL_H

#include "gd32g5x3.h"

typedef struct {
    uint32_t IIC_SCL_PORT;
    uint32_t IIC_SCL_PIN;
    uint32_t IIC_SDA_PORT;
    uint32_t IIC_SDA_PIN;
} iic_bus_t;

void IIC_Start(iic_bus_t *bus);
void IIC_Stop(iic_bus_t *bus);
uint8_t IIC_WriteByte(iic_bus_t *bus, uint8_t data);
uint8_t IIC_ReadByte(iic_bus_t *bus, uint8_t data);
uint8_t IIC_Write_Multi_Byte(iic_bus_t *bus, uint8_t dev_addr, uint8_t reg, uint8_t len, uint8_t *buf);
uint8_t IIC_Read_Multi_Byte(iic_bus_t *bus, uint8_t dev_addr, uint8_t reg, uint8_t len, uint8_t *buf);
void IICInit(iic_bus_t *bus);

#endif