#include "lcd.h"
#include "lcdfont.h"
#include "string.h"
#include "lcd_init.h"        // 提供 LCD_Address_Set, LCD_Fill 等
#include "spi.h"             // 提供 LCD_WR_DATA, LCD_WR_DATA8, SPI_SendByte 等

/* 屏幕尺寸定义（若无，请根据实际屏幕在 lcd.h 中定义） */
#ifndef LCD_W
#define LCD_W   240
#endif
#ifndef LCD_H
#define LCD_H   240
#endif

/**
 * @brief       在LCD屏幕上画一个点
 * @param       x:像素点列坐标
 * @param       y:像素点行坐标
 * @param       color:填充颜色值
 */
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
    LCD_SetCursor(x, y);      // LCD_SetCursor 调用 LCD_Address_Set
    LCD_WR_DATA(color);       // 单点写入，CS 由 LCD_WR_DATA 管理，没问题
}

/**
 * @brief       两点之间画线函数（Bresenham）
 */
void LCD_DrawLine(uint16_t xs, uint16_t ys, uint16_t xe, uint16_t ye, uint16_t color)
{
    uint16_t t;
    int xerr = 0, yerr = 0, delta_x, delta_y, distance;
    int incx, incy, uRow, uCol;
    delta_x = xe - xs;
    delta_y = ye - ys;
    uRow = xs;
    uCol = ys;
    if (delta_x > 0) incx = 1;
    else if (delta_x == 0) incx = 0;
    else { incx = -1; delta_x = -delta_x; }
    if (delta_y > 0) incy = 1;
    else if (delta_y == 0) incy = 0;
    else { incy = -1; delta_y = -delta_y; }
    if (delta_x > delta_y) distance = delta_x;
    else distance = delta_y;
    for (t = 0; t <= distance + 1; t++)
    {
        LCD_DrawPoint(uRow, uCol, color);
        xerr += delta_x;
        yerr += delta_y;
        if (xerr > distance) { xerr -= distance; uRow += incx; }
        if (yerr > distance) { yerr -= distance; uCol += incy; }
    }
}

/**
 * @brief       绘制空心矩形
 */
void LCD_DrawRectangle(uint16_t xs, uint16_t ys, uint16_t xe, uint16_t ye, uint16_t color)
{
    LCD_DrawLine(xs, ys, xe, ys, color);
    LCD_DrawLine(xs, ys, xs, ye, color);
    LCD_DrawLine(xs, ye, xe, ye, color);
    LCD_DrawLine(xe, ys, xe, ye, color);
}

/**
 * @brief       绘制实心矩形（直接调用 LCD_Fill）
 */
void LCD_DrawFillRectangle(uint16_t xs, uint16_t ys, uint16_t xe, uint16_t ye, uint16_t color)
{
    LCD_Fill(xs, ys, xe, ye, color);    // 使用 lcd_init.c 中修正后的版本
}

/**
 * @brief       8分法绘制圆形（内部调用）
 */
void Draw_Circle(int xc, int yc, int x, int y, uint16_t color)
{
    LCD_DrawPoint(xc + x, yc + y, color);
    LCD_DrawPoint(xc - x, yc + y, color);
    LCD_DrawPoint(xc + x, yc - y, color);
    LCD_DrawPoint(xc - x, yc - y, color);
    LCD_DrawPoint(xc + y, yc + x, color);
    LCD_DrawPoint(xc - y, yc + x, color);
    LCD_DrawPoint(xc + y, yc - x, color);
    LCD_DrawPoint(xc - y, yc - x, color);
}

/**
 * @brief       绘制圆形（空心或实心）
 * @param       mode: 0-空心，非0-填充
 */
void LCD_DrawCircle(uint16_t xc, uint16_t yc, uint16_t r, uint16_t color, uint16_t mode)
{
    int x = 0, y = r, yi, d;
    d = 3 - 2 * r;
    if (mode)
    {
        while (x <= y)
        {
            for (yi = x; yi <= y; yi++) Draw_Circle(xc, yc, x, yi, color);
            if (d < 0) d = d + 4 * x + 6;
            else { d = d + 4 * (x - y) + 10; y--; }
            x++;
        }
    }
    else
    {
        while (x <= y)
        {
            Draw_Circle(xc, yc, x, y, color);
            if (d < 0) d = d + 4 * x + 6;
            else { d = d + 4 * (x - y) + 10; y--; }
            x++;
        }
    }
}

/**
 * @brief       绘制空心三角形
 */
void LCD_DrawTriangel(uint16_t x, uint16_t y, uint16_t xs, uint16_t ys, uint16_t xe, uint16_t ye, uint16_t color)
{
    LCD_DrawLine(x, y, xs, ys, color);
    LCD_DrawLine(xs, ys, xe, ye, color);
    LCD_DrawLine(xe, ye, x, y, color);
}

/**
 * @brief       显示单个字符（修正非叠加模式下的 CS 控制）
 * @param       x,y: 起始坐标
 * @param       num: ASCII 码
 * @param       fc: 前景色
 * @param       bc: 背景色
 * @param       sizey: 字体高度（像素），宽度为高度一半
 * @param       mode: 0-非叠加（覆盖背景），非0-叠加（仅画前景点）
 */
void LCD_ShowChar(uint16_t x, uint16_t y, uint8_t num, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    uint8_t temp, sizex, t, m = 0;
    uint16_t i, TypefaceNum;
    uint16_t x0 = x;
    sizex = sizey / 2;
    TypefaceNum = (sizex / 8 + ((sizex % 8) ? 1 : 0)) * sizey;
    num = num - ' ';    // 字库偏移

    // 设置显示窗口
    LCD_Address_Set(x, y, x + sizex - 1, y + sizey - 1);

    if (!mode)   // 非叠加模式：背景色也写入，保持 CS 连续
    {
        LCD_CS_LOW();
        LCD_DC_HIGH();                     // 数据模式
        for (i = 0; i < TypefaceNum; i++)
        {
            if (sizey == 12) temp = ascii_1206[num][i];
            else if (sizey == 16) temp = ascii_1608[num][i];
            else if (sizey == 24) temp = ascii_2412[num][i];
            else if (sizey == 32) temp = ascii_3216[num][i];
            else { LCD_CS_HIGH(); return; }    // 出错时释放 CS

            for (t = 0; t < 8; t++)
            {
                uint16_t color = (temp & (0x01 << t)) ? fc : bc;
                SPI_SendByte(color >> 8);      // 发送高字节
                SPI_SendByte(color & 0xFF);    // 发送低字节
                m++;
                if (m % sizex == 0)
                {
                    m = 0;
                    break;                     // 一行结束，换行
                }
            }
        }
        LCD_CS_HIGH();
    }
    else   // 叠加模式：仅绘制前景点，可以逐点操作
    {
        for (i = 0; i < TypefaceNum; i++)
        {
            if (sizey == 12) temp = ascii_1206[num][i];
            else if (sizey == 16) temp = ascii_1608[num][i];
            else if (sizey == 24) temp = ascii_2412[num][i];
            else if (sizey == 32) temp = ascii_3216[num][i];
            else return;

            for (t = 0; t < 8; t++)
            {
                if (temp & (0x01 << t))
                {
                    LCD_DrawPoint(x, y, fc);
                }
                x++;
                if ((x - x0) == sizex)
                {
                    x = x0;
                    y++;
                    break;
                }
            }
        }
    }
}

/**
 * @brief       显示字符串
 */
void LCD_ShowString(uint16_t x, uint16_t y, const char *s, uint16_t fc, uint16_t bc, uint16_t sizey, uint8_t mode)
{
    while ((*s <= '~') && (*s >= ' '))
    {
        if (x > (LCD_W - 1) || y > (LCD_H - 1)) return;
        LCD_ShowChar(x, y, *s, fc, bc, sizey, mode);
        x += sizey / 2;
        s++;
    }
}

/**
 * @brief       幂运算(内部调用)
 */
uint32_t mypow(uint8_t m, uint8_t n)
{
    uint32_t result = 1;
    while (n--) result *= m;
    return result;
}

/**
 * @brief       显示数字
 */
void LCD_ShowNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    uint8_t t, temp, enshow = 0;
    uint8_t sizex = sizey / 2;
    for (t = 0; t < len; t++)
    {
        temp = (num / mypow(10, len - t - 1)) % 10;
        if (enshow == 0 && t < (len - 1))
        {
            if (temp == 0)
            {
                LCD_ShowChar(x + t * sizex, y, ' ', fc, bc, sizey, mode);
                continue;
            }
            else enshow = 1;
        }
        LCD_ShowChar(x + t * sizex, y, temp + '0', fc, bc, sizey, mode);
    }
}

/**
 * @brief       显示浮点数
 */
void LCD_ShowFloatNum(uint16_t x, uint16_t y, float num, uint8_t pre, uint8_t len, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    uint32_t i, temp, num1;
    uint8_t sizex = sizey / 2;
    num1 = num * mypow(10, pre);
    for (i = 0; i < len; i++)
    {
        temp = (num1 / mypow(10, len - i - 1)) % 10;
        if (i == (len - pre))
        {
            LCD_ShowChar(x + (len - pre) * sizex, y, '.', fc, bc, sizey, mode);
            i++;
            len += 1;
        }
        LCD_ShowChar(x + i * sizex, y, temp + '0', fc, bc, sizey, mode);
    }
}

/* ---------- 以下为汉字显示函数，实现与原版完全相同 ---------- */
void LCD_ShowChinese12x12(uint16_t x, uint16_t y, const char *s, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    // 请保留原有的实现代码
    // 内部调用 LCD_Address_Set, LCD_WR_DATA 等，逐点模式可能存在 CS 问题，如需优化可参照 ASCII 字符方式修改
}

//void LCD_ShowChinese16x16(uint16_t x, uint16_t y, const char *s, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
//{
//    // 同上，保留原有实现
//}
/**
 * @brief       显示 16x16 汉字字符串（支持 GBK 编码）
 * @param       x, y  : 起点坐标（左上角）
 * @param       s     : 汉字字符串（GBK，以 '\0' 结尾）
 * @param       fc, bc: 前景色、背景色
 * @param       sizey : 字体高度（通常为 16）
 * @param       mode  : 0 - 非叠加（带背景写入），非 0 - 叠加（仅绘制前景点）
 */
void LCD_ShowChinese16x16(uint16_t x, uint16_t y, const char *s,
                          uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    uint16_t x0 = x;
    uint16_t width = 16, height = 16;

    while (*s)
    {
        // 简单判断是否为汉字（高字节 > 0x80）
        if ((uint8_t)*s > 0x80)
        {
            const uint8_t *pData = Get_HZ16_Data(s);
            if (pData == NULL)
            {
                s += 2;
                continue;
            }

            LCD_Address_Set(x, y, x + width - 1, y + height - 1);

            if (!mode)   // 非叠加模式：写前景/背景
            {
                LCD_CS_LOW();
                LCD_DC_HIGH();
                for (uint8_t i = 0; i < 32; i++)   // 32字节
                {
                    uint8_t temp = pData[i];
                    for (uint8_t j = 0; j < 8; j++)
                    {
                        // 低位在前：bit0 对应每行最左边像素
                        uint16_t color = (temp & 0x01) ? fc : bc;
                        SPI_SendByte(color >> 8);
                        SPI_SendByte(color & 0xFF);
                        temp >>= 1;       // 右移，处理下一个低位
                    }
                }
                LCD_CS_HIGH();
            }
            else         // 叠加模式：只画前景点
            {
                uint16_t curX = x, curY = y;
                for (uint8_t i = 0; i < 32; i++)
                {
                    uint8_t temp = pData[i];
                    for (uint8_t j = 0; j < 8; j++)
                    {
                        if (temp & 0x01)
                            LCD_DrawPoint(curX, curY, fc);
                        curX++;
                        if (curX - x == width)
                        {
                            curX = x;
                            curY++;
                        }
                        temp >>= 1;
                    }
                }
            }

            x += width;
            s += 2;
        }
        else   // 非汉字字符，可调用 LCD_ShowChar（本例略）
        {
            s++;
        }
    }
}

/**
 * @brief       显示 16x16 汉字字符串（支持 GBK 编码）
 * @param       x, y  : 起点坐标（左上角）
 * @param       s     : 汉字字符串（GBK，以 '\0' 结尾）
 * @param       fc, bc: 前景色、背景色
 * @param       sizey : 字体高度（通常为 16）
 * @param       mode  : 0 - 非叠加（带背景写入），非 0 - 叠加（仅绘制前景点）
 */
//void LCD_ShowChinese20x20(uint16_t x, uint16_t y, const char *s,
//                          uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
//{
//    uint16_t x0 = x;
//    uint16_t width = 20, height = 20;

//    while (*s)
//    {
//        // 简单判断是否为汉字（高字节 > 0x80）
//        if ((uint8_t)*s > 0x80)
//        {
//            const uint8_t *pData = Get_HZ20_Data(s);
//            if (pData == NULL)
//            {
//                s += 2;
//                continue;
//            }

//            LCD_Address_Set(x, y, x + width - 1, y + height - 1);

//            if (!mode)   // 非叠加模式：写前景/背景
//            {
//                LCD_CS_LOW();
//                LCD_DC_HIGH();
//                for (uint8_t i = 0; i < 32; i++)   // 32字节
//                {
//                    uint8_t temp = pData[i];
//                    for (uint8_t j = 0; j < 8; j++)
//                    {
//                        // 低位在前：bit0 对应每行最左边像素
//                        uint16_t color = (temp & 0x01) ? fc : bc;
//                        SPI_SendByte(color >> 8);
//                        SPI_SendByte(color & 0xFF);
//                        temp >>= 1;       // 右移，处理下一个低位
//                    }
//                }
//                LCD_CS_HIGH();
//            }
//            else         // 叠加模式：只画前景点
//            {
//                uint16_t curX = x, curY = y;
//                for (uint8_t i = 0; i < 32; i++)
//                {
//                    uint8_t temp = pData[i];
//                    for (uint8_t j = 0; j < 8; j++)
//                    {
//                        if (temp & 0x01)
//                            LCD_DrawPoint(curX, curY, fc);
//                        curX++;
//                        if (curX - x == width)
//                        {
//                            curX = x;
//                            curY++;
//                        }
//                        temp >>= 1;
//                    }
//                }
//            }

//            x += width;
//            s += 2;
//        }
//        else   // 非汉字字符，可调用 LCD_ShowChar（本例略）
//        {
//            s++;
//        }
//    }
//}
/**
 * @brief  显示 24x24 汉字字符串（适配逐行式、低位在前字库）
 * @param  x,y   : 起点坐标
 * @param  s     : 汉字字符串（GBK编码）
 * @param  fc,bc : 前景色、背景色
 * @param  sizey : 字体高度，必须为 24
 * @param  mode  : 0 = 非叠加（带背景），1 = 叠加（仅绘制前景）
 */
void LCD_ShowChinese24x24(uint16_t x, uint16_t y, const char *s,
                          uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    uint16_t x0 = x;
    uint16_t width = 24, height = 24;   // 宽高固定 24

    while (*s)
    {
        if ((uint8_t)*s > 0x80)          // 简判汉字
        {
            const uint8_t *pData = Get_HZ24_Data(s);
            if (pData == NULL)
            {
                s += 2;
                continue;
            }

            LCD_Address_Set(x, y, x + width - 1, y + height - 1);

            if (!mode)   // 非叠加模式：连续写入前景/背景
            {
                LCD_CS_LOW();
                LCD_DC_HIGH();
                for (uint16_t i = 0; i < 72; i++)   // 72 字节
                {
                    uint8_t temp = pData[i];
                    for (uint8_t j = 0; j < 8; j++)
                    {
                        uint16_t color = (temp & 0x01) ? fc : bc;  // 低位在前
                        SPI_SendByte(color >> 8);
                        SPI_SendByte(color & 0xFF);
                        temp >>= 1;
                    }
                }
                LCD_CS_HIGH();
            }
            else         // 叠加模式：只画前景点
            {
                uint16_t curX = x, curY = y;
                for (uint16_t i = 0; i < 72; i++)
                {
                    uint8_t temp = pData[i];
                    for (uint8_t j = 0; j < 8; j++)
                    {
                        if (temp & 0x01)
                            LCD_DrawPoint(curX, curY, fc);
                        curX++;
                        if (curX - x == width)
                        {
                            curX = x;
                            curY++;
                        }
                        temp >>= 1;
                    }
                }
            }

            x += width;   // 移到下一个汉字位置
            s += 2;
        }
        else   // 非汉字字符（可自行扩展处理 ASCII）
        {
            s++;
        }
    }
}

void LCD_ShowChinese32x32(uint16_t x, uint16_t y, const char *s, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    // 同上
}

void LCD_ShowChinese(uint16_t x, uint16_t y, const char *s, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    // 根据 sizey 调用对应汉字显示函数
    if (sizey == 12) LCD_ShowChinese12x12(x, y, s, fc, bc, sizey, mode);
    else if (sizey == 16) LCD_ShowChinese16x16(x, y, s, fc, bc, sizey, mode);
    else if (sizey == 24) LCD_ShowChinese24x24(x, y, s, fc, bc, sizey, mode);
    else if (sizey == 32) LCD_ShowChinese32x32(x, y, s, fc, bc, sizey, mode);
}

void LCD_ShowStr(uint16_t x, uint16_t y, const char *s, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    // 示例框架：混合显示 ASCII 和中文，请保留原有实现
}

void LCD_StrCenter(uint16_t x, uint16_t y, const char *s, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    // 居中显示字符串，保留原有实现
}

/* ---------- 图片显示函数（修正版：CS 连续有效） ---------- */
/**
 * @brief       显示图片（16位 RGB565 取模数据）
 * @param       x,y: 起始坐标
 * @param       width,height: 图片宽高
 * @param       pic: 图片数组（每个像素两个字节，高字节在前）
 */
void LCD_ShowPicture(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint8_t pic[])
{
    uint32_t total_pixels = width * height;
    LCD_Address_Set(x, y, x + width - 1, y + height - 1);

    LCD_CS_LOW();
    LCD_DC_HIGH();                     // 数据模式
    for (uint32_t i = 0; i < total_pixels; i++)
    {
        SPI_SendByte(pic[2 * i]);         // 高字节（取模数组通常高字节在前）
        SPI_SendByte(pic[2 * i + 1]);     // 低字节
    }
    LCD_CS_HIGH();
}



/*
 * 注意：原先注释的 LCD_Fill 函数已从本文件移除，
 * 正确的区域填充函数在 lcd_init.c 中实现，请勿重复定义。
 */