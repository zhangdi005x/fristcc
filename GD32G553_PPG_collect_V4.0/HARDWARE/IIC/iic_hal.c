#include "iic_hal.h"
#include "delay.h"
#include "gd32g5x3.h"
#include "gd32g5x3_gpio.h"

// 定义返回值
#ifndef SUCCESS
#define SUCCESS 0
#endif
#ifndef ERROR
#define ERROR 1
#endif

/**
  * @brief SDA线输入模式配置（带上拉）
  * @param bus I2C总线结构体指针
  */
void SDA_Input_Mode(iic_bus_t *bus)
{
    gpio_mode_set(bus->IIC_SDA_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, bus->IIC_SDA_PIN);
}

/**
  * @brief SDA线输出模式配置（开漏输出，无上拉）
  * @param bus I2C总线结构体指针
  */
void SDA_Output_Mode(iic_bus_t *bus)
{
    gpio_mode_set(bus->IIC_SDA_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, bus->IIC_SDA_PIN);
    gpio_output_options_set(bus->IIC_SDA_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_85MHZ, bus->IIC_SDA_PIN);
}

/**
  * @brief SDA线输出一个位
  * @param val 输出的数据（非0为高电平，0为低电平）
  */
void SDA_Output(iic_bus_t *bus, uint16_t val)
{
    if (val)
        gpio_bit_set(bus->IIC_SDA_PORT, bus->IIC_SDA_PIN);
    else
        gpio_bit_reset(bus->IIC_SDA_PORT, bus->IIC_SDA_PIN);
}

/**
  * @brief SCL线输出一个位
  * @param val 输出的数据（非0为高电平，0为低电平）
  */
void SCL_Output(iic_bus_t *bus, uint16_t val)
{
    if (val)
        gpio_bit_set(bus->IIC_SCL_PORT, bus->IIC_SCL_PIN);
    else
        gpio_bit_reset(bus->IIC_SCL_PORT, bus->IIC_SCL_PIN);
}

/**
  * @brief SDA输入一位
  * @param bus I2C总线结构体指针
  * @retval GPIO读入位（1或0）
  */
uint8_t SDA_Input(iic_bus_t *bus)
{
    return (gpio_input_bit_get(bus->IIC_SDA_PORT, bus->IIC_SDA_PIN) != RESET) ? 1 : 0;
}

/**
  * @brief IIC起始信号
  * @param bus I2C总线结构体指针
  */
void IICStart(iic_bus_t *bus)
{
    SDA_Output(bus, 1);
    delay_us(2);
    SCL_Output(bus, 1);
    delay_us(1);
    SDA_Output(bus, 0);
    delay_us(1);
    SCL_Output(bus, 0);
    delay_us(1);
}

/**
  * @brief IIC结束信号
  * @param bus I2C总线结构体指针
  */
void IICStop(iic_bus_t *bus)
{
    SCL_Output(bus, 0);
    delay_us(2);
    SDA_Output(bus, 0);
    delay_us(1);
    SCL_Output(bus, 1);
    delay_us(1);
    SDA_Output(bus, 1);
    delay_us(1);
}

/**
  * @brief IIC等待确认信号（带超时）
  * @param bus I2C总线结构体指针
  * @retval SUCCESS 收到ACK，ERROR 未收到ACK
  */
unsigned char IICWaitAck(iic_bus_t *bus)
{
    unsigned short cErrTime = 5;   // 超时计数，可根据需要增加
    SDA_Input_Mode(bus);
    SCL_Output(bus, 1);
    while (SDA_Input(bus))
    {
        cErrTime--;
        delay_us(1);
        if (0 == cErrTime)
        {
            SDA_Output_Mode(bus);
            IICStop(bus);
            return ERROR;
        }
    }
    SDA_Output_Mode(bus);
    SCL_Output(bus, 0);
    delay_us(2);
    return SUCCESS;
}

/**
  * @brief IIC发送确认信号（ACK）
  * @param bus I2C总线结构体指针
  */
void IICSendAck(iic_bus_t *bus)
{
    SDA_Output(bus, 0);
    delay_us(1);
    SCL_Output(bus, 1);
    delay_us(1);
    SCL_Output(bus, 0);
    delay_us(1);
}

/**
  * @brief IIC发送非确认信号（NACK）
  * @param bus I2C总线结构体指针
  */
void IICSendNotAck(iic_bus_t *bus)
{
    SDA_Output(bus, 1);
    delay_us(1);
    SCL_Output(bus, 1);
    delay_us(1);
    SCL_Output(bus, 0);
    delay_us(2);
}

/**
  * @brief IIC发送一个字节
  * @param cSendByte 需要发送的字节（8位）
  */
void IICSendByte(iic_bus_t *bus, unsigned char cSendByte)
{
    unsigned char i = 8;
    while (i--)
    {
        SCL_Output(bus, 0);
        delay_us(2);
        SDA_Output(bus, cSendByte & 0x80);
        delay_us(1);
        cSendByte += cSendByte;   // 左移一位
        delay_us(1);
        SCL_Output(bus, 1);
        delay_us(1);
    }
    SCL_Output(bus, 0);
    delay_us(2);
}

/**
  * @brief IIC接收一个字节
  * @param bus I2C总线结构体指针
  * @retval 接收到的字节（8位）
  */
unsigned char IICReceiveByte(iic_bus_t *bus)
{
    unsigned char i = 8;
    unsigned char cR_Byte = 0;
    SDA_Input_Mode(bus);
    while (i--)
    {
        cR_Byte += cR_Byte;
        SCL_Output(bus, 0);
        delay_us(2);
        SCL_Output(bus, 1);
        delay_us(1);
        cR_Byte |= SDA_Input(bus);
    }
    SCL_Output(bus, 0);
    SDA_Output_Mode(bus);
    return cR_Byte;
}

/**
  * @brief IIC单字节写操作（8位数据）
  * @param daddr 设备地址（7位）
  * @param reg   寄存器地址
  * @param data  写入数据
  * @retval 0成功，1失败
  */
uint8_t IIC_Write_One_Byte(iic_bus_t *bus, uint8_t daddr, uint8_t reg, uint8_t data)
{
    IICStart(bus);
    IICSendByte(bus, daddr << 1);
    if (IICWaitAck(bus)) { IICStop(bus); return 1; }

    IICSendByte(bus, reg);
    if (IICWaitAck(bus)) { IICStop(bus); return 1; }

    IICSendByte(bus, data);
    if (IICWaitAck(bus)) { IICStop(bus); return 1; }

    IICStop(bus);
    delay_us(1);
    return 0;
}

/**
  * @brief IIC多字节写操作（8位数据数组）
  * @param daddr  设备地址（7位）
  * @param reg    寄存器起始地址
  * @param length 数据长度（字节数）
  * @param buff   数据缓冲区
  * @retval 0成功，1失败
  */
uint8_t IIC_Write_Multi_Byte(iic_bus_t *bus, uint8_t daddr, uint8_t reg, uint8_t length, uint8_t buff[])
{
    unsigned char i;
    IICStart(bus);
    IICSendByte(bus, daddr << 1);
    if (IICWaitAck(bus)) { IICStop(bus); return 1; }

    IICSendByte(bus, reg);
    if (IICWaitAck(bus)) { IICStop(bus); return 1; }

    for (i = 0; i < length; i++)
    {
        IICSendByte(bus, buff[i]);
        if (IICWaitAck(bus)) { IICStop(bus); return 1; }
    }

    IICStop(bus);
    delay_us(1);
    return 0;
}

/**
  * @brief IIC单字节读操作（8位数据）
  * @param daddr  设备地址（7位）
  * @param reg    寄存器地址
  * @retval 读取到的数据，若通信失败返回0xFF
  * @note   0xFF可能是有效数据也可能是错误，调用者需自行判断或改用带状态返回的版本
  */
unsigned char IIC_Read_One_Byte(iic_bus_t *bus, uint8_t daddr, uint8_t reg)
{
    unsigned char dat = 0xFF;

    IICStart(bus);
    IICSendByte(bus, daddr << 1);
    if (IICWaitAck(bus)) { IICStop(bus); return 0xFF; }

    IICSendByte(bus, reg);
    if (IICWaitAck(bus)) { IICStop(bus); return 0xFF; }

    IICStart(bus);
    IICSendByte(bus, (daddr << 1) | 0x01);
    if (IICWaitAck(bus)) { IICStop(bus); return 0xFF; }

    dat = IICReceiveByte(bus);
    IICSendNotAck(bus);
    IICStop(bus);
    return dat;
}

/**
  * @brief IIC多字节读操作（8位数据数组）
  * @param daddr  设备地址（7位）
  * @param reg    寄存器起始地址
  * @param length 数据长度（字节数）
  * @param buff   数据缓冲区（用于存储读取的数据）
  * @retval 0成功，1失败
  */
uint8_t IIC_Read_Multi_Byte(iic_bus_t *bus, uint8_t daddr, uint8_t reg, uint8_t length, uint8_t buff[])
{
    unsigned char i;
    IICStart(bus);
    IICSendByte(bus, daddr << 1);
    if (IICWaitAck(bus)) { IICStop(bus); return 1; }

    IICSendByte(bus, reg);
    if (IICWaitAck(bus)) { IICStop(bus); return 1; }

    IICStart(bus);
    IICSendByte(bus, (daddr << 1) | 0x01);
    if (IICWaitAck(bus)) { IICStop(bus); return 1; }

    for (i = 0; i < length; i++)
    {
        buff[i] = IICReceiveByte(bus);
        if (i < length - 1)
            IICSendAck(bus);
    }
    IICSendNotAck(bus);
    IICStop(bus);
    return 0;
}

/**
  * @brief IIC总线初始化（开漏输出，内部上拉）
  * @param bus I2C总线结构体指针
  * @note  使用前需使能对应GPIO端口时钟，例如：rcu_periph_clock_enable(RCU_GPIOB);
  */
void IICInit(iic_bus_t *bus)
{
    // 配置SCL：开漏输出，内部上拉
    gpio_mode_set(bus->IIC_SCL_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, bus->IIC_SCL_PIN);
    gpio_output_options_set(bus->IIC_SCL_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_85MHZ, bus->IIC_SCL_PIN);

    // 配置SDA：开漏输出，内部上拉
    gpio_mode_set(bus->IIC_SDA_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, bus->IIC_SDA_PIN);
    gpio_output_options_set(bus->IIC_SDA_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_85MHZ, bus->IIC_SDA_PIN);

    // 初始状态：SCL和SDA均为高电平
    SCL_Output(bus, 1);
    SDA_Output(bus, 1);
    delay_us(5);
}