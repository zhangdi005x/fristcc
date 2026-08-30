/******************************************************************************
 * @file     max30102.c
 * @brief    MAX30102 驱动 (GD32F303 硬件 I2C0)
 * @note     SCL->PB6, SDA->PB7, INT->PA1
 * @version  V2.0
 ******************************************************************************/

#include "max30102.h"

///* 微秒延时（基于 SysTick） */
//static void delay_us(uint32_t us)
//{
//    uint32_t ticks = us * (SystemCoreClock / 1000000);
//    uint32_t start = SysTick->VAL;
//    while ((start - SysTick->VAL) < ticks);
//}

/*========================================================================
 * GPIO 初始化：INT 引脚 (PA1 上拉输入)
 *========================================================================*/
void MAX30102_GPIO_Init(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);
    gpio_init(GPIOA, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, MAX30102_INT_PIN);
}

/*========================================================================
 * 硬件 I2C0 初始化 (PB6=SCL, PB7=SDA)，无阻塞，安全
 *========================================================================*/
void MAX30102_I2C_Init(void)
{
    /* 1. 使能 GPIOB 和 I2C0 时钟 */
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_I2C0);

    /* 2. 强制释放 I2C 总线（避免总线锁死） */
    gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, MAX30102_IIC_SCL_PIN | MAX30102_IIC_SDA_PIN);
    gpio_bit_set(GPIOB, MAX30102_IIC_SCL_PIN | MAX30102_IIC_SDA_PIN);
    delay_1ms(2);

    /* 3. 软件复位 I2C0 */
    i2c_deinit(I2C0);

    /* 4. 配置为复用开漏输出 */
    gpio_init(GPIOB, GPIO_MODE_AF_OD, GPIO_OSPEED_50MHZ, MAX30102_IIC_SCL_PIN | MAX30102_IIC_SDA_PIN);

    /* 5. 配置 I2C 时钟 100kHz */
    i2c_clock_config(I2C0, 100000, I2C_DTCY_2);

    /* 6. 配置为主机模式，7位地址 */
    i2c_mode_addr_config(I2C0, I2C_I2CMODE_ENABLE, I2C_ADDFORMAT_7BITS, 0x78);

    /* 7. 使能 I2C0 及自动应答 */
    i2c_enable(I2C0);
    i2c_ack_config(I2C0, I2C_ACK_ENABLE);
}

/*========================================================================
 * 写寄存器（带超时返回错误码）
 * 返回值：0=成功，非0=超时错误
 *========================================================================*/
uint8_t MAX30102_WriteReg(uint8_t reg, uint8_t value)
{
    uint32_t timeout;

    /* 发送起始信号 */
    i2c_start_on_bus(I2C0);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_SBSEND) && --timeout);
    if (timeout == 0) return 1;

    /* 发送设备地址（写方向） */
    i2c_master_addressing(I2C0, MAX30102_WR_ADDR, I2C_TRANSMITTER);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_ADDSEND) && --timeout);
    if (timeout == 0) return 2;
    i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);

    /* 发送寄存器地址 */
    i2c_data_transmit(I2C0, reg);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_TBE) && --timeout);
    if (timeout == 0) return 3;

    /* 发送数据 */
    i2c_data_transmit(I2C0, value);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_TBE) && --timeout);
    if (timeout == 0) return 4;

    /* 发送停止信号 */
    i2c_stop_on_bus(I2C0);
    timeout = 0xFFFF;
    while (i2c_flag_get(I2C0, I2C_FLAG_STPDET) && --timeout);

    delay_1ms(1);
    return 0;
}

/*========================================================================
 * 读寄存器（带超时）
 *========================================================================*/
uint8_t MAX30102_ReadReg(uint8_t reg)
{
    uint8_t data;
    uint32_t timeout;

    /* 第一阶段：写寄存器地址 */
    i2c_start_on_bus(I2C0);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_SBSEND) && --timeout);
    if (timeout == 0) return 0xFF;

    i2c_master_addressing(I2C0, MAX30102_WR_ADDR, I2C_TRANSMITTER);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_ADDSEND) && --timeout);
    if (timeout == 0) return 0xFF;
    i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);

    i2c_data_transmit(I2C0, reg);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_TBE) && --timeout);
    if (timeout == 0) return 0xFF;

    /* 第二阶段：重新启动，切换为读方向 */
    i2c_start_on_bus(I2C0);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_SBSEND) && --timeout);
    if (timeout == 0) return 0xFF;

    i2c_master_addressing(I2C0, MAX30102_WR_ADDR, I2C_RECEIVER);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_ADDSEND) && --timeout);
    if (timeout == 0) return 0xFF;

    /* 读取单字节，提前关闭应答并发送停止位 */
    i2c_ack_config(I2C0, I2C_ACK_DISABLE);
    i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);
    i2c_stop_on_bus(I2C0);

    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_RBNE) && --timeout);
    if (timeout == 0) return 0xFF;
    data = i2c_data_receive(I2C0);

    i2c_ack_config(I2C0, I2C_ACK_ENABLE);
    timeout = 0xFFFF;
    while (i2c_flag_get(I2C0, I2C_FLAG_STPDET) && --timeout);

    delay_1ms(1);
    return data;
}

/*========================================================================
 * 从 FIFO 读取一组样本（红光 + 红外，18位）
 *========================================================================*/
void MAX30102_ReadFIFO(uint32_t *red, uint32_t *ir)
{
    uint8_t buf[6];
    uint8_t i;
    uint32_t timeout;

    /* 发送 FIFO 数据寄存器地址 */
    i2c_start_on_bus(I2C0);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_SBSEND) && --timeout);
    if (timeout == 0) return;

    i2c_master_addressing(I2C0, MAX30102_WR_ADDR, I2C_TRANSMITTER);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_ADDSEND) && --timeout);
    if (timeout == 0) return;
    i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);

    i2c_data_transmit(I2C0, REG_FIFO_DATA);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_TBE) && --timeout);
    if (timeout == 0) return;

    /* 重新启动，进入接收模式 */
    i2c_start_on_bus(I2C0);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_SBSEND) && --timeout);
    if (timeout == 0) return;

    i2c_master_addressing(I2C0, MAX30102_WR_ADDR, I2C_RECEIVER);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_ADDSEND) && --timeout);
    if (timeout == 0) return;

    /* 连续读取 6 字节，前 5 字节应答，最后字节非应答 */
    for (i = 0; i < 5; i++)
    {
        i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);
        timeout = 0xFFFF;
        while (!i2c_flag_get(I2C0, I2C_FLAG_RBNE) && --timeout);
        if (timeout == 0) return;
        buf[i] = i2c_data_receive(I2C0);
    }
    /* 最后一个字节 */
    i2c_ack_config(I2C0, I2C_ACK_DISABLE);
    i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);
    i2c_stop_on_bus(I2C0);
    timeout = 0xFFFF;
    while (!i2c_flag_get(I2C0, I2C_FLAG_RBNE) && --timeout);
    if (timeout == 0) return;
    buf[5] = i2c_data_receive(I2C0);

    i2c_ack_config(I2C0, I2C_ACK_ENABLE);
    timeout = 0xFFFF;
    while (i2c_flag_get(I2C0, I2C_FLAG_STPDET) && --timeout);

    /* 组合数据 */
    *red = ((uint32_t)buf[0] << 16) | ((uint32_t)buf[1] << 8) | buf[2];
    *red &= 0x03FFFF;
    *ir  = ((uint32_t)buf[3] << 16) | ((uint32_t)buf[4] << 8) | buf[5];
    *ir  &= 0x03FFFF;
}

/*========================================================================
 * 软复位 MAX30102
 *========================================================================*/
void MAX30102_Reset(void)
{
    MAX30102_WriteReg(REG_MODE_CONFIG, 0x40);
    MAX30102_WriteReg(REG_MODE_CONFIG, 0x40);
    delay_1ms(100);
}

/*========================================================================
 * MAX30102 完整初始化（SpO2 模式，100Hz，LED 电流 7mA）
 *========================================================================*/
void MAX30102_Init(void)
{
    MAX30102_GPIO_Init();
    MAX30102_I2C_Init();
    MAX30102_Reset();

    /* 中断使能：FIFO almost full */
    MAX30102_WriteReg(REG_INTR_ENABLE_1, 0x40);
    MAX30102_WriteReg(REG_INTR_ENABLE_2, 0x00);

    /* FIFO 配置：采样平均=1，FIFO 满后覆盖，almost full = 15 */
    MAX30102_WriteReg(REG_FIFO_CONFIG, 0x0F);

    /* 模式配置：SpO2 模式（红光+红外） */
    MAX30102_WriteReg(REG_MODE_CONFIG, 0x03);

    /* SpO2 配置：ADC 范围 4096nA，采样率 100Hz，LED 脉宽 400us */
    MAX30102_WriteReg(REG_SPO2_CONFIG, 0x27);

    /* LED 电流：红光 ~7mA，红外 ~7mA */
    MAX30102_WriteReg(REG_LED1_PA, 0x24);
    MAX30102_WriteReg(REG_LED2_PA, 0x24);

    /* 清除 FIFO 指针 */
    MAX30102_WriteReg(REG_FIFO_WR_PTR, 0x00);
    MAX30102_WriteReg(REG_OVF_COUNTER, 0x00);
    MAX30102_WriteReg(REG_FIFO_RD_PTR, 0x00);
}

/*========================================================================
 * 读取器件 ID（应为 0x15）
 *========================================================================*/
uint8_t MAX30102_GetPartID(void)
{
    return MAX30102_ReadReg(REG_PART_ID);
}

/***************************** END OF FILE *********************************/
