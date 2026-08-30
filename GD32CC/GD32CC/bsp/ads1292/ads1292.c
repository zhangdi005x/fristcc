/*================================================================
 * ads1292.c
 *
 * 修正记录：
 *  [FIX-1] SPI读时序：CPHA=1 → 在 SCK 下降沿后采样 MISO
 *  [FIX-2] 上电时序：PWDN脉冲→等待tPOR→RESET命令→SDATAC
 *  [FIX-3] RDATAC模式下直接读，不发带CS的命令
 *  [FIX-4] CONFIG2=0xA0（内部参考，不开测试信号）
 *================================================================*/
#include "ads1292.h"
#include "uart.h"

volatile uint8_t ads_buf[9];

/*----------------------------------------------------------------
 * 延时（GD32F303CBT6 @ 120MHz）
 *----------------------------------------------------------------*/
static void dly_ms(uint32_t ms)
{
    /* 120MHz 下每 ms 约循环 15000 次（含NOP+跳转开销） */
    for (volatile uint32_t i = 0; i < ms * 15000u; i++) { __NOP(); }
}

static void dly_us(uint32_t us)
{
    for (volatile uint32_t i = 0; i < us * 15u; i++) { __NOP(); }
}

/*----------------------------------------------------------------
 * 串口调试辅助
 *----------------------------------------------------------------*/
void uart_hex(uint8_t v)
{
    const char h[] = "0123456789ABCDEF";
    uart1_send_byte(h[v >> 4]);
    uart1_send_byte(h[v & 0x0F]);
}

void uart_s32(int32_t n)
{
    if (n == 0) { uart1_send_byte('0'); return; }
    if (n  < 0) { uart1_send_byte('-'); n = -n; }
    char  buf[12];
    uint8_t i = 0;
    while (n > 0) { buf[i++] = (char)('0' + n % 10); n /= 10; }
    while (i > 0) { uart1_send_byte(buf[--i]); }
}

/*================================================================
 * GPIO 初始化
 *================================================================*/
void ecg_gpio_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_AF);

    /* 禁用JTAG保留SWD，释放PB3(JTDO)为普通GPIO */
    gpio_pin_remap_config(GPIO_SWJ_SWDPENABLE_REMAP, ENABLE);

    /* SCK(PA5) MOSI(PA7) → 推挽输出 50MHz */
    gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ,
              GPIO_PIN_5 | GPIO_PIN_7);

    /* MISO(PA6) → 浮空输入 */
    gpio_init(GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ,
              GPIO_PIN_6);

    /* PWDN(PB0) START(PB1) CS(PB5) → 推挽输出 */
    gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ,
              GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_5);

    /* DRDY(PB3) → 浮空输入 */
    gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ,
              GPIO_PIN_3);

    /* 初始电平 */
    SCK_L();        /* CPOL=0: 空闲低 */
    MOSI_L();
    CS_H();         /* 片选无效 */
    START_L();
    PWD_L();        /* 掉电，ecg_init 中再拉高 */
}

/*================================================================
 * 软件SPI — 写一字节
 * Mode 1 (CPOL=0, CPHA=1)：上升沿主机输出/从机锁存
 *   SCK低时准备MOSI → SCK拉高 → 从机在上升沿采样
 *================================================================*/
void ecg_spi_write(uint8_t dat)
{
    for (int8_t i = 7; i >= 0; i--)
    {
        SCK_L();
        if (dat & (1u << i)) MOSI_H(); else MOSI_L();
        dly_us(2);   /* 建立时间 */
        SCK_H();     /* ↑ 从机在上升沿锁存 MOSI */
        dly_us(2);   /* 保持时间 */
    }
    SCK_L();         /* 回到空闲低 */
    dly_us(1);
}

/*================================================================
 * 软件SPI — 读一字节                        ← [FIX-1] 关键修正
 *
 * Mode 1 (CPOL=0, CPHA=1)：
 *   ADS1292 在 SCK **下降沿** 更新 MISO
 *   主机必须在 SCK 下降沿之后读取 MISO
 *
 * 时序：
 *   SCK: _/￣\_/￣\_/￣\...
 *              ↑       ← 主机在此处（下降沿后）读 MISO
 *================================================================*/
uint8_t ecg_spi_read(void)
{
    uint8_t r = 0;

    for (int8_t i = 7; i >= 0; i--)
    {
        SCK_H();                          /* 上升沿：触发从机准备下一位 */
        dly_us(2);
        SCK_L();                          /* ↓ 下降沿：ADS1292更新MISO */
        dly_us(2);                        /* 等待 MISO 稳定 (tDOUT≤40ns) */
        if (MISO_RD()) r |= (1u << i);   /* ← 在下降沿后读，数据已稳定 */
    }
    /* SCK 已处于低电平（空闲状态），无需额外处理 */
    return r;
}

/*================================================================
 * 写命令（带CS）—— 仅在 SDATAC 模式下调用
 *================================================================*/
void ecg_write_cmd(uint8_t cmd)
{
    CS_L();
    dly_us(5);
    ecg_spi_write(cmd);
    dly_us(5);
    CS_H();
    dly_us(50);
}

/*================================================================
 * 写寄存器 —— 仅在 SDATAC 模式下调用
 * 帧格式: [WREG|addr][0x00][data]
 *================================================================*/
void ecg_write_reg(uint8_t reg, uint8_t val)
{
    CS_L();
    dly_us(5);
    ecg_spi_write(CMD_WREG | (reg & 0x1Fu));
    ecg_spi_write(0x00u);    /* 写1个寄存器，第二字节 = n-1 = 0 */
    ecg_spi_write(val);
    dly_us(5);
    CS_H();
    dly_us(50);
}

/*================================================================
 * 读寄存器 —— 仅在 SDATAC 模式下调用
 * 帧格式: [RREG|addr][0x00] → 读1字节
 *================================================================*/
uint8_t ecg_read_reg(uint8_t reg)
{
    uint8_t val;
    CS_L();
    dly_us(5);
    ecg_spi_write(CMD_RREG | (reg & 0x1Fu));
    ecg_spi_write(0x00u);
    val = ecg_spi_read();
    dly_us(5);
    CS_H();
    dly_us(50);
    return val;
}

/*================================================================
 * 读连续数据（RDATAC 模式专用）           ← [FIX-3]
 * DRDY 拉低后 CS 拉低，直接连读9字节
 * 不发任何命令字节
 *================================================================*/
void ecg_read_data(uint8_t *buf)
{
    uint8_t i;
    CS_L();
    dly_us(5);
    for (i = 0; i < 9u; i++)
    {
        buf[i] = ecg_spi_read();
    }
    dly_us(5);
    CS_H();
}

/*================================================================
 * 24bit 有符号解析（带符号扩展）
 * 数据帧：[0-2]=状态  [3-5]=CH1  [6-8]=CH2
 *================================================================*/
int32_t ecg_ch1(const uint8_t *buf)
{
    int32_t r = ((int32_t)buf[3] << 16)
              | ((int32_t)buf[4] <<  8)
              |  (int32_t)buf[5];
    if (r & 0x00800000L) r |= (int32_t)0xFF000000L;  /* 符号扩展 */
    return r;
}

int32_t ecg_ch2(const uint8_t *buf)
{
    int32_t r = ((int32_t)buf[6] << 16)
              | ((int32_t)buf[7] <<  8)
              |  (int32_t)buf[8];
    if (r & 0x00800000L) r |= (int32_t)0xFF000000L;
    return r;
}

/*================================================================
 * ADS1292 完整初始化序列                  ← [FIX-2] 严格时序
 *
 * 参考 ADS1292 datasheet Section 9.4:
 *  Power-Up → tPOR等待 → SDATAC → 配置寄存器 → START → RDATAC
 *================================================================*/
void ecg_init(void)
{
    uart1_send_string((uint8_t *)"[1] GPIO init\r\n");
    ecg_gpio_init();

    uart1_send_string((uint8_t *)"[2] PWDN power on, wait tPOR...\r\n");
    PWD_L();
    dly_ms(10);
    PWD_H();
    dly_ms(1000);             /* 等待内部参考和振荡器稳定 */

    uart1_send_string((uint8_t *)"[3] RESET cmd\r\n");
    ecg_write_cmd(CMD_RESET);
    dly_ms(100);

    uart1_send_string((uint8_t *)"[4] SDATAC\r\n");
    ecg_write_cmd(CMD_SDATAC);
    dly_ms(10);

    /*===========================
     * 寄存器配置（修正版）
     * 目的：正常心电采集，排除一切干扰
     *===========================*/
    uart1_send_string((uint8_t *)"[5] Config regs\r\n");

    /* CONFIG1: 500 SPS */
    ecg_write_reg(REG_CONFIG1,   0x02);

    /* CONFIG2: 内部参考使能，关测试信号，关导联脱落比较器 */
    ecg_write_reg(REG_CONFIG2,   0xA0);   /* 1010 0000 */

    /* 关导联脱落检测，排除电流源干扰 */
    ecg_write_reg(REG_LOFF,      0x00);   /* 全部关掉 */

//    /* CH1: 增益 2，正常输入 */
//    ecg_write_reg(REG_CH1SET,    (0x00u | (2u<<4) | 0x00u));  /* 增益2 */
//    /* CH2: 增益 2，正常输入 */
//    ecg_write_reg(REG_CH2SET,    (0x00u | (2u<<4) | 0x00u));
    /* CH1: 增益 1，正常输入 */
    ecg_write_reg(REG_CH1SET,    (0x00u | (1u<<4) | 0x00u));  // 0x10
    /* CH2: 增益 1，正常输入 */
    ecg_write_reg(REG_CH2SET,    (0x00u | (1u<<4) | 0x00u));  // 0x10


    /* 暂时关闭 RLD，避免引入干扰 */
    ecg_write_reg(REG_RLD_SENS,  0x00);

    /* 关导联脱落检测选择 */
    ecg_write_reg(REG_LOFF_SENS, 0x00);

    /* 关呼吸解调 */
    ecg_write_reg(REG_RESP1,     0x00);
    ecg_write_reg(REG_RESP2,     0x00);

    /* GPIO 设为输入 */
    ecg_write_reg(REG_GPIO,      0x0C);

    /*===========================
     * 回读验证
     *===========================*/
    uint8_t id   = ecg_read_reg(REG_ID);
    uint8_t cfg1 = ecg_read_reg(REG_CONFIG1);
    uint8_t cfg2 = ecg_read_reg(REG_CONFIG2);
    uint8_t ch1s = ecg_read_reg(REG_CH1SET);
    uint8_t ch2s = ecg_read_reg(REG_CH2SET);

    uart1_send_string((uint8_t *)"[6] ID=0x");   uart_hex(id);
    uart1_send_string((uint8_t *)" CFG1=0x");    uart_hex(cfg1);
    uart1_send_string((uint8_t *)" CFG2=0x");    uart_hex(cfg2);
    uart1_send_string((uint8_t *)" CH1=0x");     uart_hex(ch1s);
    uart1_send_string((uint8_t *)" CH2=0x");     uart_hex(ch2s);
    uart1_send_string((uint8_t *)"\r\n");

    if (id != 0x72u && id != 0x73u)
    {
        uart1_send_string((uint8_t *)"[ERR] ID mismatch!\r\n");
    }

    /*===========================
     * 启动转换（START 引脚拉高 + RDATAC）
     *===========================*/
    uart1_send_string((uint8_t *)"[7] START + RDATAC\r\n");
    START_H();
    dly_ms(10);
    ecg_write_cmd(CMD_RDATAC);
    dly_ms(10);

    uart1_send_string((uint8_t *)"[OK] Ready.\r\n");
}
