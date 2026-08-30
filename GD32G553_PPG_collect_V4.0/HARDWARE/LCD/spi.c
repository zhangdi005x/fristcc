#include "spi.h"
#include "delay.h"      // 提供 delay_us, delay_ms

/* ---------- 软件 SPI 延时配置 ---------- */
#define SPI_DELAY_US    2       /* 微秒，根据 SCK 频率需要调整 */

/* ---------- 硬件复位函数（内部调用） ---------- */
static void LCD_HardReset(void)
{
    LCD_RES_LOW();
    delay_ms(20);               /* 确保 ≥10μs，这里给 20ms */
    LCD_RES_HIGH();
    delay_ms(120);              /* 等待内部初始化 */
}

/* ---------- 软件 SPI 发送一个字节（MSB 优先，模式 3） ---------- */
void SPI_SendByte(uint8_t data)    /* 去掉 static，供 lcd_init.c 调用 */
{
    for (uint8_t i = 0; i < 8; i++)
    {
        if (data & 0x80)
            LCD_MOSI_HIGH();
        else
            LCD_MOSI_LOW();

        delay_us(SPI_DELAY_US);

        LCD_SCK_LOW();
        delay_us(SPI_DELAY_US);
        LCD_SCK_HIGH();
        delay_us(SPI_DELAY_US);

        data <<= 1;
    }
}

/* ---------- GPIO 初始化（推挽输出，含复位时序） ---------- */
void LCD_GPIO_Init(void)
{
    /* 使能 GPIO 时钟 */
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);

    /* SCK 和 MOSI */
    gpio_mode_set(LCD_SCK_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_SCK_PIN);
    gpio_output_options_set(LCD_SCK_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, LCD_SCK_PIN);

    gpio_mode_set(LCD_MOSI_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_MOSI_PIN);
    gpio_output_options_set(LCD_MOSI_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, LCD_MOSI_PIN);

    /* 控制引脚 */
    gpio_mode_set(LCD_RES_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_RES_PIN);
    gpio_output_options_set(LCD_RES_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, LCD_RES_PIN);

    gpio_mode_set(LCD_DC_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_DC_PIN);
    gpio_output_options_set(LCD_DC_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, LCD_DC_PIN);

    gpio_mode_set(LCD_CS_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_CS_PIN);
    gpio_output_options_set(LCD_CS_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, LCD_CS_PIN);

    gpio_mode_set(LCD_BLK_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LCD_BLK_PIN);
    gpio_output_options_set(LCD_BLK_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, LCD_BLK_PIN);

    /* 初始空闲电平 */
    LCD_SCK_HIGH();
    LCD_CS_HIGH();
    LCD_DC_HIGH();
    LCD_BLK_HIGH();

    /* 执行一次硬件复位 */
    LCD_HardReset();
}

/* ---------- 写命令 ---------- */
void LCD_WR_REG(uint8_t reg)
{
    LCD_CS_LOW();
    LCD_DC_LOW();
    SPI_SendByte(reg);
    LCD_DC_HIGH();
    LCD_CS_HIGH();
}

/* ---------- 写 8 位数据 ---------- */
void LCD_WR_DATA8(uint8_t dat)
{
    LCD_CS_LOW();
    LCD_DC_HIGH();
    SPI_SendByte(dat);
    LCD_CS_HIGH();
}

/* ---------- 写 16 位数据 ---------- */
void LCD_WR_DATA(uint16_t dat)
{
    LCD_CS_LOW();
    LCD_DC_HIGH();
    SPI_SendByte(dat >> 8);
    SPI_SendByte(dat & 0xFF);
    LCD_CS_HIGH();
}