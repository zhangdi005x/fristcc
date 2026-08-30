#include "lcd_init.h"
#include "spi.h"        // 需包含 SPI_SendByte 声明
#include "delay.h"      // delay_ms, delay_us

/* 屏幕方向宏，未定义时默认为 0 */
#ifndef USE_HORIZONTAL
#define USE_HORIZONTAL  0
#endif
extern void USART1_Printf(const char *fmt, ...);
/**
 * @brief       设置显示窗口（行列地址）
 * @param       xs: 列起始地址
 * @param       ys: 行起始地址
 * @param       xe: 列结束地址
 * @param       ye: 行结束地址
 * @note        本驱动芯片需要将 Y 或 X 坐标偏移 5 个像素，
 *              具体偏移方向由 USE_HORIZONTAL 决定。
 */
void LCD_Address_Set(uint16_t xs, uint16_t ys, uint16_t xe, uint16_t ye)
{
    if (USE_HORIZONTAL == 0 || USE_HORIZONTAL == 1)
    {
        LCD_WR_REG(0x2A);               // 列地址设置
        LCD_WR_DATA(xs);
        LCD_WR_DATA(xe);
        LCD_WR_REG(0x2B);               // 行地址设置
        LCD_WR_DATA(ys + 5);
        LCD_WR_DATA(ye + 5);
        LCD_WR_REG(0x2C);               // 储存器写
    }
    else
    {
        LCD_WR_REG(0x2A);               // 列地址设置
        LCD_WR_DATA(xs + 5);
        LCD_WR_DATA(xe + 5);
        LCD_WR_REG(0x2B);               // 行地址设置
        LCD_WR_DATA(ys);
        LCD_WR_DATA(ye);
        LCD_WR_REG(0x2C);               // 储存器写
    }
}

/**
 * @brief       设置光标位置（单点）
 * @param       x: 列坐标
 * @param       y: 行坐标
 */
void LCD_SetCursor(uint16_t x, uint16_t y)
{
    LCD_Address_Set(x, y, x, y);
}

/**
 * @brief       指定颜色填充区域（已修正 CS 问题）
 * @param       xs, ys: 起始坐标
 * @param       xe, ye: 结束坐标
 * @param       color:   填充颜色 (RGB565)
 * @note        在整个填充过程中，CS 保持低电平，直接发送像素数据，
 *              避免因反复拉高拉低 CS 导致传输中断。
 */
void LCD_Fill(uint16_t xs, uint16_t ys, uint16_t xe, uint16_t ye, uint16_t color)
{
    uint32_t total_pixels = (uint32_t)(xe - xs + 1) * (ye - ys + 1);

    // 设置显示窗口
    LCD_Address_Set(xs, ys, xe, ye);

    // 开始连续写数据
    LCD_CS_LOW();
    LCD_DC_HIGH();                      // 数据模式

    for (uint32_t i = 0; i < total_pixels; i++)
    {
        SPI_SendByte(color >> 8);       // 发送高 8 位
        SPI_SendByte(color & 0xFF);     // 发送低 8 位
    }

    LCD_CS_HIGH();                      // 全部发送完成后再释放片选
}

/**
 * @brief       初始化 LCD
 * @note        包含硬件复位、退出睡眠、初始化序列等。
 */
void LCD_Init(void)
{
    USART1_Printf("[LCD_Init] Start\r\n");

    // 1. 初始化 GPIO（仅配置引脚，不含复位）
    USART1_Printf("[LCD_Init] GPIO Init...\r\n");
    LCD_GPIO_Init();
    USART1_Printf("[LCD_Init] GPIO Init Done\r\n");

    // 2. 手动硬件复位
    USART1_Printf("[LCD_Init] Hard Reset: LOW\r\n");
    LCD_RES_HIGH();
    delay_ms(50);
    LCD_RES_LOW();
    delay_ms(50);
    LCD_RES_HIGH();
    delay_ms(120);
    USART1_Printf("[LCD_Init] Hard Reset Done\r\n");

    // 3. 打开背光
    USART1_Printf("[LCD_Init] Backlight ON\r\n");
    LCD_BLK_LOW();

    // 4. 退出睡眠模式
    USART1_Printf("[LCD_Init] Exit Sleep (0x11)...\r\n");
    LCD_WR_REG(0x11);
    delay_ms(120);
    USART1_Printf("[LCD_Init] Exit Sleep Done\r\n");

    // 5. 初始化命令序列
    USART1_Printf("[LCD_Init] Init Sequence Start\r\n");

    LCD_WR_REG(0xF0);
    LCD_WR_DATA8(0x11);
    USART1_Printf("[LCD_Init] Cmd: 0xF0, 0x11\r\n");

    LCD_WR_REG(0xD6);
    LCD_WR_DATA8(0xCB);
    USART1_Printf("[LCD_Init] Cmd: 0xD6, 0xCB\r\n");

    LCD_WR_REG(0xB1);
    LCD_WR_DATA8(0x05);
    LCD_WR_DATA8(0x3C);
    LCD_WR_DATA8(0x3C);
    USART1_Printf("[LCD_Init] Cmd: 0xB1, 0x05,0x3C,0x3C\r\n");

    LCD_WR_REG(0xB2);
    LCD_WR_DATA8(0x05);
    LCD_WR_DATA8(0x3C);
    LCD_WR_DATA8(0x3C);
    USART1_Printf("[LCD_Init] Cmd: 0xB2, 0x05,0x3C,0x3C\r\n");

    LCD_WR_REG(0xB3);
    LCD_WR_DATA8(0x05);
    LCD_WR_DATA8(0x3C);
    LCD_WR_DATA8(0x3C);
    LCD_WR_DATA8(0x05);
    LCD_WR_DATA8(0x3C);
    LCD_WR_DATA8(0x3C);
    USART1_Printf("[LCD_Init] Cmd: 0xB3, 0x05,0x3C,0x3C,0x05,0x3C,0x3C\r\n");

    LCD_WR_REG(0xB4);
    LCD_WR_DATA8(0x03);
    LCD_WR_DATA8(0x02);
    USART1_Printf("[LCD_Init] Cmd: 0xB4, 0x03,0x02\r\n");

    LCD_WR_REG(0xC0);
    LCD_WR_DATA8(0x68);
    LCD_WR_DATA8(0x08);
    LCD_WR_DATA8(0x84);
    USART1_Printf("[LCD_Init] Cmd: 0xC0, 0x68,0x08,0x84\r\n");

    LCD_WR_REG(0xC1);
    LCD_WR_DATA8(0xC4);
    USART1_Printf("[LCD_Init] Cmd: 0xC1, 0xC4\r\n");

    LCD_WR_REG(0xC2);
    LCD_WR_DATA8(0x0D);
    LCD_WR_DATA8(0x00);
    USART1_Printf("[LCD_Init] Cmd: 0xC2, 0x0D,0x00\r\n");

    LCD_WR_REG(0xC3);
    LCD_WR_DATA8(0x8D);
    LCD_WR_DATA8(0x2A);
    USART1_Printf("[LCD_Init] Cmd: 0xC3, 0x8D,0x2A\r\n");

    LCD_WR_REG(0xC4);
    LCD_WR_DATA8(0x8D);
    LCD_WR_DATA8(0xEE);
    USART1_Printf("[LCD_Init] Cmd: 0xC4, 0x8D,0xEE\r\n");

    LCD_WR_REG(0xC5);
    LCD_WR_DATA8(0x16);
    USART1_Printf("[LCD_Init] Cmd: 0xC5, 0x16\r\n");

    LCD_WR_REG(0xE0);
    LCD_WR_DATA8(0x12);
    LCD_WR_DATA8(0x1B);
    LCD_WR_DATA8(0x01);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x05);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x02);
    LCD_WR_DATA8(0x0D);
    LCD_WR_DATA8(0x29);
    LCD_WR_DATA8(0x37);
    LCD_WR_DATA8(0x10);
    LCD_WR_DATA8(0x10);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x00);
    USART1_Printf("[LCD_Init] Cmd: 0xE0 (gamma+)\r\n");

    LCD_WR_REG(0xE1);
    LCD_WR_DATA8(0x0D);
    LCD_WR_DATA8(0x1E);
    LCD_WR_DATA8(0x06);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x06);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x06);
    LCD_WR_DATA8(0x11);
    LCD_WR_DATA8(0x33);
    LCD_WR_DATA8(0x39);
    LCD_WR_DATA8(0x10);
    LCD_WR_DATA8(0x0B);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x00);
    USART1_Printf("[LCD_Init] Cmd: 0xE1 (gamma-)\r\n");

    LCD_WR_REG(0x35);
    LCD_WR_DATA8(0x00);
    USART1_Printf("[LCD_Init] Cmd: 0x35, 0x00\r\n");

    LCD_WR_REG(0x3A);
    LCD_WR_DATA8(0x05);   // 16 位色 (RGB565)
    USART1_Printf("[LCD_Init] Cmd: 0x3A, 0x05 (RGB565)\r\n");

    LCD_WR_REG(0x36);
    if (USE_HORIZONTAL == 0)
        LCD_WR_DATA8(0xC8);
    else if (USE_HORIZONTAL == 1)
        LCD_WR_DATA8(0x08);
    else if (USE_HORIZONTAL == 2)
        LCD_WR_DATA8(0xA8);
    else
        LCD_WR_DATA8(0x78);
    USART1_Printf("[LCD_Init] Cmd: 0x36 (MADCTL)\r\n");

    // 再次退出睡眠（增强兼容性）
    USART1_Printf("[LCD_Init] Exit Sleep Again (0x11)...\r\n");
    LCD_WR_REG(0x11);
    delay_ms(120);
    USART1_Printf("[LCD_Init] Exit Sleep Again Done\r\n");

    // 开启显示
    USART1_Printf("[LCD_Init] Display ON (0x29)...\r\n");
    LCD_WR_REG(0x29);
    USART1_Printf("[LCD_Init] Init Complete\r\n");
}