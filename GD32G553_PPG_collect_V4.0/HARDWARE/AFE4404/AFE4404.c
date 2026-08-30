/**
 * @file    AFE4404.c
 * @brief   AFE4404 low level API (修复写错误，优化读-修改-写，增加重试与错误记录，保持 void 接口)
 */

#include "AFE4404.h"
#include "delay.h"
#include <stdio.h>

#define AFE4404_REG_WR_BUF_LEN  4
#define AFE4404_REG_RD_BUF_LEN  3

/* I2C 通信重试次数 */
#define I2C_RETRY_COUNT         3

/* 记录最后一次 I2C 错误（0=成功，非0=失败），可调用 afe4404_get_last_error() 获取 */
static uint8_t last_i2c_error = 0;

/* I2C 总线实例（引脚与 gd32g5x3_init.c 匹配） */
iic_bus_t AFE4404_dev1 = {
    .IIC_SDA_PORT = GPIOB,
    .IIC_SCL_PORT = GPIOB,
    .IIC_SDA_PIN  = GPIO_PIN_6,
    .IIC_SCL_PIN  = GPIO_PIN_5,
};

iic_bus_t AFE4404_dev2 = {
    .IIC_SDA_PORT = GPIOB,
    .IIC_SCL_PORT = GPIOB,
    .IIC_SDA_PIN  = GPIO_PIN_2,
    .IIC_SCL_PIN  = GPIO_PIN_1,
};

/* 底层 I2C 写（带重试），返回 0=成功，非0=失败 */
static uint8_t afe_bus_wr(uint8_t *pDat, uint8_t len, uint8_t afe4404_num)
{
    uint8_t ret, retry = I2C_RETRY_COUNT;
    uint8_t err = 1;

    while (retry--) {
        switch(afe4404_num) {
            case 1:
                ret = IIC_Write_Multi_Byte(&AFE4404_dev1, AFE4404_I2C_ADDR, pDat[0], len - 1, pDat + 1);
                break;
            case 2:
                ret = IIC_Write_Multi_Byte(&AFE4404_dev2, AFE4404_I2C_ADDR, pDat[0], len - 1, pDat + 1);
                break;
            default:
                return 1;
        }
        if (ret == 0) {
            err = 0;
            break;
        }
        delay_ms(1);
    }
    last_i2c_error = err;
    return err;
}

/* 底层 I2C 读（带重试），返回 0=成功，非0=失败 */
static uint8_t afe_bus_rd(uint8_t addr, uint32_t *pDat, uint8_t afe4404_num)
{
    uint8_t pBuf[3] = {0};
    uint8_t ret, retry = I2C_RETRY_COUNT;
    uint8_t err = 1;

    while (retry--) {
        switch(afe4404_num) {
            case 1:
                ret = IIC_Read_Multi_Byte(&AFE4404_dev1, AFE4404_I2C_ADDR, addr, 3, pBuf);
                break;
            case 2:
                ret = IIC_Read_Multi_Byte(&AFE4404_dev2, AFE4404_I2C_ADDR, addr, 3, pBuf);
                break;
            default:
                return 1;
        }
        if (ret == 0) {
            err = 0;
            break;
        }
        delay_ms(1);
    }
    if (err == 0) {
        *pDat = ((uint32_t)pBuf[0] << 16) | ((uint32_t)pBuf[1] << 8) | pBuf[2];
    }
    last_i2c_error = err;
    return err;
}

/* 写寄存器（直接写，无副作用），保持 void，内部记录错误 */
void afe4404_reg_wr(uint8_t reg_addr, uint32_t val, uint8_t afe4404_num)
{
    uint8_t wr_buf[AFE4404_REG_WR_BUF_LEN];

    wr_buf[0] = reg_addr;
    wr_buf[3] = (uint8_t)(val & 0xFF);
    wr_buf[2] = (uint8_t)((val >> 8) & 0xFF);
    wr_buf[1] = (uint8_t)((val >> 16) & 0xFF);
    afe_bus_wr(wr_buf, AFE4404_REG_WR_BUF_LEN, afe4404_num);
}

/* 读寄存器（使用读-修改-写方式设置 READ 位，保护 CONTROL0 其他位），保持 void */
void afe4404_reg_rd(uint8_t reg_addr, uint32_t *p_val, uint8_t afe4404_num)
{
    uint32_t ctrl0_val;
    uint8_t ret;

    /* 1. 读取当前 CONTROL0 值 */
    ret = afe_bus_rd(CONTROL0, &ctrl0_val, afe4404_num);
    if (ret) return;

    /* 2. 设置 READ 位（最低位为1），其他位保持不变 */
    ctrl0_val |= REG_READ;

    /* 3. 写回 CONTROL0 */
    afe4404_reg_wr(CONTROL0, ctrl0_val, afe4404_num);

    /* 4. 读取目标寄存器 */
    afe_bus_rd(reg_addr, p_val, afe4404_num);

    /* 5. 可选：清除 READ 位（恢复原值，不影响后续操作）*/
    ctrl0_val &= ~REG_READ;
    afe4404_reg_wr(CONTROL0, ctrl0_val, afe4404_num);
}

/* 带掩码写寄存器（读-修改-写），保持 void */
void afe4404_reg_wr_msk(uint8_t addr, uint32_t data, uint32_t msk, uint8_t afe4404_num)
{
    uint32_t data_rd, data_wr;
    afe4404_reg_rd(addr, &data_rd, afe4404_num);
    data_wr = (data_rd & ~msk) | (data & msk);
    afe4404_reg_wr(addr, data_wr, afe4404_num);
}

/* 获取最后一次 I2C 错误状态（0=成功，非0=失败） */
uint8_t afe4404_get_last_error(void)
{
    return last_i2c_error;
}

/*==============================================================================
 * 高层配置函数（保持 void，内部错误已记录，可通过 afe4404_get_last_error 查询）
 *============================================================================*/
void afe4404_set_led_range(uint32_t range, uint8_t afe4404_num)
{
    afe4404_reg_wr_msk(CONTROL2, range, LED_RANGE_MASK, afe4404_num);
}

void afe4404_sw_reset(uint8_t afe4404_num)
{
    afe4404_reg_wr(CONTROL0, SW_RST, afe4404_num);
}

void afe4404_timer_reset(uint8_t afe4404_num)
{
    afe4404_reg_wr(CONTROL0, TIM_CNT_RST, afe4404_num);
}

void afe4404_timer_handle(afe4404_timer_t opera, uint8_t afe4404_num)
{
    afe4404_reg_wr_msk(CONTROL1, opera, TIMEREN_MASK, afe4404_num);
}

void afe4404_set_ave_num(uint32_t val, uint8_t afe4404_num)
{
    afe4404_reg_wr_msk(CONTROL1, val, NUMAV_MASK, afe4404_num);
}

void afe4404_osc_enable(uint8_t afe4404_num)
{
    afe4404_reg_wr_msk(CONTROL2, OSC_INTERNAL, OSC_ENABLE_MASK, afe4404_num);
}

void afe4404_set_ambdac(afe4404_ambdac_t val, uint8_t afe4404_num)
{
    uint32_t tmp = POL_DAC_LED2_MASK | POL_DAC_AMB1_MASK | POL_DAC_LED1_MASK | POL_DAC_AMB2_MASK;
    tmp |= ((uint32_t)val) << 5;
    tmp |= ((uint32_t)val) << 10;
    tmp |= ((uint32_t)val) << 15;
    tmp |= val;
    afe4404_reg_wr(AMB_DAC_REG, tmp, afe4404_num);
}

void afe4404_set_cf_led(afe4404_cf_led_t val, uint8_t afe4404_num)
{
    afe4404_reg_wr_msk(TIA_GAIN, val, CF_LED2_MASK, afe4404_num);
}

void afe4404_set_rf_led(afe4404_rf_led_t val, uint8_t afe4404_num)
{
    afe4404_reg_wr_msk(TIA_GAIN, val, RF_LED2_MASK, afe4404_num);
}

void afe4404_set_led1_curr(uint8_t val, uint8_t afe4404_num)
{
    afe4404_reg_wr_msk(LEDCNTRL, ((uint32_t)val) << 0, LED1_CURR_MASK, afe4404_num);
}

void afe4404_set_led2_curr(uint8_t val, uint8_t afe4404_num)
{
    afe4404_reg_wr_msk(LEDCNTRL, ((uint32_t)val) << 6, LED2_CURR_MASK, afe4404_num);
}

void afe4404_set_led3_curr(uint8_t val, uint8_t afe4404_num)
{
    afe4404_reg_wr_msk(LEDCNTRL, ((uint32_t)val) << 12, LED3_CURR_MASK, afe4404_num);
}

void afe4404_load_timing_conf(uint8_t afe4404_num)
{
    afe4404_reg_wr(PRPCOUNT, PRP & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED2LEDSTC, LED2LEDSTC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED2LEDENDC, LED2LEDENDC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED2STC, LED2STC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED2ENDC, LED2ENDC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ADCRSTSTCT0, ADCRSTSTCT0_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ADCRSTENDCT0, ADCRSTENDCT0_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED2CONVST, LED2CONVST_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED2CONVEND, LED2CONVEND_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED3LEDSTC, LED3LEDSTC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED3LEDENDC, LED3LEDENDC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ALED2STC, ALED2STC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ALED2ENDC, ALED2ENDC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ADCRSTSTCT1, ADCRSTSTCT1_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ADCRSTENDCT1, ADCRSTENDCT1_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ALED2CONVST, ALED2CONVST_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ALED2CONVEND, ALED2CONVEND_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED1LEDSTC, LED1LEDSTC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED1LEDENDC, LED1LEDENDC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED1STC, LED1STC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED1ENDC, LED1ENDC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ADCRSTSTCT2, ADCRSTSTCT2_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ADCRSTENDCT2, ADCRSTENDCT2_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED1CONVST, LED1CONVST_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(LED1CONVEND, LED1CONVEND_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ALED1STC, ALED1STC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ALED1ENDC, ALED1ENDC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ADCRSTSTCT3, ADCRSTSTCT3_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ADCRSTENDCT3, ADCRSTENDCT3_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ALED1CONVST, ALED1CONVST_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(ALED1CONVEND, ALED1CONVEND_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(PDNCYCLESTC, PDNCYCLESTC_VAL & TIME_REG_MASK, afe4404_num);
    afe4404_reg_wr(PDNCYCLEENDC, PDNCYCLEENDC_VAL, afe4404_num);
}

void afe4404_reg_dump(uint32_t *p_reg_arr, uint16_t *p_dat_len, uint8_t afe4404_num)
{
    uint8_t i = 0, addr = 0;
    *p_dat_len = 0;
    for (i = 1; i < (AFE4404_REG_END_ADDR - AFE4404_REG_START_ADDR + 1); i++) {
        addr = i + AFE4404_REG_START_ADDR;
        afe4404_reg_rd(addr, &p_reg_arr[i - 1], afe4404_num);
    }
    *p_dat_len = i;
}

static inline int32_t CONV_24_TO_32(uint32_t data)
{
    if (data & 0x00800000) {
        return (int32_t)(data | 0xFF000000);
    } else {
        return (int32_t)(data & 0x007FFFFF);
    }
}

void afe4404_get_sample_data(afe4404_sample_data_t *p_data, uint8_t afe4404_num)
{
    uint32_t rd_dat;
    afe4404_reg_rd(LED2VAL, &rd_dat, afe4404_num);
    p_data->led_val[1] = CONV_24_TO_32(rd_dat);
    afe4404_reg_rd(LED1VAL, &rd_dat, afe4404_num);
    p_data->led_val[0] = CONV_24_TO_32(rd_dat);
    afe4404_reg_rd(LED3VAL, &rd_dat, afe4404_num);
    p_data->led_val[2] = CONV_24_TO_32(rd_dat);
}

/* GPIO 初始化（硬件复位） */
void afe4404_gpio_init(uint8_t afe4404_num)
{
    switch(afe4404_num) {
        case 1:
            // 配置复位引脚
            gpio_mode_set(AFE_RST_1_GPIO_Port, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, AFE_RST_1_Pin);
            gpio_output_options_set(AFE_RST_1_GPIO_Port, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, AFE_RST_1_Pin);
            // 硬件复位
            gpio_bit_reset(AFE_RST_1_GPIO_Port, AFE_RST_1_Pin);
            delay_ms(10);
            gpio_bit_set(AFE_RST_1_GPIO_Port, AFE_RST_1_Pin);
            delay_ms(20);   // 延长稳定时间
            IICInit(&AFE4404_dev1);
            break;
        case 2:
            // 类似配置
            gpio_mode_set(AFE_RST_2_GPIO_Port, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, AFE_RST_2_Pin);
            gpio_output_options_set(AFE_RST_2_GPIO_Port, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, AFE_RST_2_Pin);
            gpio_bit_reset(AFE_RST_2_GPIO_Port, AFE_RST_2_Pin);
            delay_ms(10);
            gpio_bit_set(AFE_RST_2_GPIO_Port, AFE_RST_2_Pin);
            delay_ms(20);
            IICInit(&AFE4404_dev2);
            break;
        default: break;
    }
}

/* 主初始化函数 */
void afe4404_init(uint8_t afe4404_num)
{
    afe4404_gpio_init(afe4404_num);
    afe4404_osc_enable(afe4404_num);
    afe4404_load_timing_conf(afe4404_num);
    afe4404_timer_handle(TIMER_ENABLE, afe4404_num);
    afe4404_set_led_range(1, afe4404_num);
    afe4404_set_ambdac(AMBDAC_047uA, afe4404_num);
    afe4404_set_cf_led(CF_LED_2_5P, afe4404_num);
    afe4404_set_rf_led(RF_LED_10K, afe4404_num);
}