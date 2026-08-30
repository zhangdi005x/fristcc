/**
 * @file                 AFE4404.h
 * @brief                AFE4404 low level API functions
 * @date                 2017/03/13
 * @author
 * @version
 * @copyright
 */

#ifndef _AFE4404_H_
#define _AFE4404_H_

#include <stdint.h>
#include <stdbool.h>
#include "iic_hal.h"
#include "delay.h"

/* I2C 地址 */
#define AFE4404_I2C_ADDR  0x58   // 8位地址

/* 引脚定义（与 gd32g5x3_init.c 保持一致） */
#define AFE_RST_1_Pin                   GPIO_PIN_3
#define AFE_RST_1_GPIO_Port             GPIOB
#define AFE_DRDY_1_Pin                  GPIO_PIN_4
#define AFE_DRDY_1_GPIO_Port            GPIOB
#define I2C_SDA_1_Pin                   GPIO_PIN_6
#define I2C_SDA_1_GPIO_Port             GPIOB
#define I2C_SCL_1_Pin                   GPIO_PIN_5
#define I2C_SCL_1_GPIO_Port             GPIOB

#define AFE_RST_2_Pin                   GPIO_PIN_4
#define AFE_RST_2_GPIO_Port             GPIOC
#define AFE_DRDY_2_Pin                  GPIO_PIN_0
#define AFE_DRDY_2_GPIO_Port            GPIOB
#define I2C_SDA_2_Pin                   GPIO_PIN_2
#define I2C_SDA_2_GPIO_Port             GPIOB
#define I2C_SCL_2_Pin                   GPIO_PIN_1
#define I2C_SCL_2_GPIO_Port             GPIOB

/* 寄存器地址范围 */
#define AFE4404_REG_START_ADDR          (0x00)
#define AFE4404_REG_END_ADDR            (0x40)

/* CONTROL0 寄存器 (Write Only) */
#define CONTROL0                        0x00
#define REG_READ                        (0x000001ul)   /* 读模式（实际无用，保留） */
#define REG_WRITE                       (0x000000ul)   /* 写模式 */
#define TIM_CNT_RST                     (0x000002ul)   /* 定时器计数器复位 */
#define SW_RST                          (0x000008ul)   /* 软件复位 */

/* CONTROL1 寄存器 (Read/Write) */
#define CONTROL1                        0x1E
#define TIMEREN_MASK                    (0x00000100)   /* 定时器使能位掩码 (bit8) */
#define NUMAV_MASK                      (0x0000000F)   /* 平均次数掩码 (bits 0-3) */

/* TIA_GAIN 寄存器 (0x21) */
#define TIA_GAIN                        0x21
#define PROG_TG_EN_MASK                 (0x00000100)   /* PROG TG 使能 */
#define CF_LED1_MASK                    (0x00000038)   /* LED1 的 CF 掩码 (bits 3-5) */
#define RF_LED1_MASK                    (0x00000007)   /* LED1 的 RF 掩码 (bits 0-2) */

/* TIA_GAIN_SEP 寄存器 (0x20) - AFE4404 可能不支持，保留 */
#define TIA_GAIN_SEP                    0x20
#define ENSEPGAIN_MASK                  (0x00000100)   /* 独立增益使能 */
#define CF_LED2_MASK                    (0x00000038)   /* LED2 CF 掩码 */
#define RF_LED2_MASK                    (0x00000007)   /* LED2 RF 掩码 */

/* LEDCNTRL 寄存器 */
#define LEDCNTRL                        0x22
#define LED2_CURR_MASK                  (0x00000FC0)   /* LED2 电流掩码 (bits 6-11) */
#define LED1_CURR_MASK                  (0x0000003F)   /* LED1 电流掩码 (bits 0-5) */
#define LED3_CURR_MASK                  (0x0003F000)   /* LED3 电流掩码 (bits 12-17) */

/* CONTROL2 寄存器 */
#define CONTROL2                        0x23
#define OSC_ENABLE_MASK                 (0x00000200)   /* 内部振荡器使能掩码 (bit9) */
#define LED_RANGE_MASK                  (0x00020000)   /* LED 电流范围掩码 (bit17) */
#define OSC_INTERNAL                    (0x00000200)   /* 内部振荡器使能值 */
#define LED_RANGE_1                     (0x00020000)   /* LED 范围 0~100mA */
#define LED_RANGE_0                     (0x00000000)   /* LED 范围 0~50mA */

/* 时钟输出寄存器 */
#define CLOCK_OUT_REG                   0x29
#define CLOCK_OUT_EN_MASK               (0x00000200)   /* 时钟输出使能 */
#define CLOCK_OUT_DIV_MASK              (0x0000001E)   /* 时钟输出分频 */

/* 只读数据寄存器 */
#define LED2VAL                         0x2A
#define LED3VAL                         0x2B
#define LED1VAL                         0x2C
#define ALED1VAL                        0x2D
#define LED2_ALED2VAL                   0x2E
#define LED1_ALED1VAL                   0x2F
#define AVG_LED2_ALED2_VAL              0x3F
#define AVG_LED1_ALED1_VAL              0x40

/* AMB_DAC 寄存器 */
#define AMB_DAC_REG                     0x3A
#define POL_DAC_LED2_MASK               0x00080000
#define POL_DAC_AMB1_MASK               0x00004000
#define POL_DAC_LED1_MASK               0x00000200
#define POL_DAC_AMB2_MASK               0x00000010
#define DAC_LED1_MASK                   0x000001E0
#define DAC_AMB2_MASK                   0x0000000F
#define DAC_AMB1_MASK                   0x00003C00
#define DAC_LED2_MASK                   0x00078000

/* 时序寄存器地址 */
#define PRPCOUNT                        0x1D
#define LED2STC                         0x01
#define LED2ENDC                        0x02
#define LED1LEDSTC                      0x03
#define LED1LEDENDC                     0x04
#define ALED2STC                        0x05
#define ALED2ENDC                       0x06
#define LED1STC                         0x07
#define LED1ENDC                        0x08
#define LED2LEDSTC                      0x09
#define LED2LEDENDC                     0x0A
#define ALED1STC                        0x0B
#define ALED1ENDC                       0x0C
#define LED2CONVST                      0x0D
#define LED2CONVEND                     0x0E
#define ALED2CONVST                     0x0F
#define ALED2CONVEND                    0x10
#define LED1CONVST                      0x11
#define LED1CONVEND                     0x12
#define ALED1CONVST                     0x13
#define ALED1CONVEND                    0x14
#define ADCRSTSTCT0                     0x15
#define ADCRSTENDCT0                    0x16
#define ADCRSTSTCT1                     0x17
#define ADCRSTENDCT1                    0x18
#define ADCRSTSTCT2                     0x19
#define ADCRSTENDCT2                    0x1A
#define ADCRSTSTCT3                     0x1B
#define ADCRSTENDCT3                    0x1C
#define LED3LEDSTC                      0x36
#define LED3LEDENDC                     0x37
#define PDNCYCLESTC                     0x32
#define PDNCYCLEENDC                    0x33
#define PROG_TG_STC                     0x34
#define PROG_TG_ENDC                    0x35

/* 时序计算参数（基于 AFE 内部时钟 4MHz，采样率 100Hz） */
#define PRF                             (200)          /* 脉冲重复频率 (Hz) */
#define DUTYCYCLE                       (5)            /* 占空比 (%) */
#define AFECLK                          (4000000)      /* AFE 内部时钟 4MHz */
#define NUMAV                           (3)            /* 默认平均次数 */
#define CLKDIV_PRF_RATIO                (1)

#define PRP                             (AFECLK/(PRF*CLKDIV_PRF_RATIO)-1)  /* PRP = 39999 */
#define ADCRESET_DELAY                  (((6/CLKDIV_PRF_RATIO) > 1)?(6/CLKDIV_PRF_RATIO) : 1)
#define DELTA                           (((PRP+1)*DUTYCYCLE)/(100))

/* 时序寄存器计算值（24 位有效） */
#define LED2LEDSTC_VAL                  0
#define LED2LEDENDC_VAL                 ((DUTYCYCLE * AFECLK) / ((100) * CLKDIV_PRF_RATIO * PRF) - 1)
#define SAMPLINGSTART_DELAY             (((80/CLKDIV_PRF_RATIO)<(2*(LED2LEDENDC_VAL-LED2LEDSTC_VAL+1)/10))?(80/CLKDIV_PRF_RATIO):(2*(LED2LEDENDC_VAL-LED2LEDSTC_VAL+1)/10))
#define LED2STC_VAL                     (LED2LEDSTC_VAL+SAMPLINGSTART_DELAY)
#define LED2ENDC_VAL                    LED2LEDENDC_VAL
#define ADCRSTSTCT0_VAL                 (LED2ENDC_VAL+2)
#define CONV_DELTA                      ((LED2LEDENDC_VAL>((((NUMAV+2)*50*4)+60)/CLKDIV_PRF_RATIO))?(LED2LEDENDC_VAL):((((NUMAV+2)*50*4)+60)/CLKDIV_PRF_RATIO))
#define ADCRSTENDCT0_VAL                (ADCRSTSTCT0_VAL+ADCRESET_DELAY)
#define LED2CONVST_VAL                  (ADCRSTENDCT0_VAL+2)
#define LED2CONVEND_VAL                 (LED2CONVST_VAL+CONV_DELTA-1)
#define LED3LEDSTC_VAL                  (LED2ENDC_VAL+1)
#define LED3LEDENDC_VAL                 (LED3LEDSTC_VAL+LED2LEDENDC_VAL)
#define ALED2STC_VAL                    (LED3LEDSTC_VAL+SAMPLINGSTART_DELAY)
#define ALED2ENDC_VAL                   LED3LEDENDC_VAL
#define ADCRSTSTCT1_VAL                 (LED2CONVEND_VAL+2)
#define ADCRSTENDCT1_VAL                (ADCRSTSTCT1_VAL+ADCRESET_DELAY)
#define ALED2CONVST_VAL                 (ADCRSTENDCT1_VAL+2)
#define ALED2CONVEND_VAL                (ALED2CONVST_VAL+CONV_DELTA-1)
#define LED1LEDSTC_VAL                  (ALED2ENDC_VAL+1)
#define LED1LEDENDC_VAL                 (LED1LEDSTC_VAL+LED2LEDENDC_VAL)
#define LED1STC_VAL                     (LED1LEDSTC_VAL+SAMPLINGSTART_DELAY)
#define LED1ENDC_VAL                    (LED1LEDENDC_VAL)
#define ADCRSTSTCT2_VAL                 (ALED2CONVEND_VAL+2)
#define ADCRSTENDCT2_VAL                (ADCRSTSTCT2_VAL+ADCRESET_DELAY)
#define LED1CONVST_VAL                  (ADCRSTENDCT2_VAL+2)
#define LED1CONVEND_VAL                 (LED1CONVST_VAL+CONV_DELTA-1)
#define ALED1STC_VAL                    (LED1ENDC_VAL+SAMPLINGSTART_DELAY)
#define ALED1ENDC_VAL                   (ALED1STC_VAL + (LED1ENDC_VAL - LED1STC_VAL))
#define ADCRSTSTCT3_VAL                 (LED1CONVEND_VAL+2)
#define ADCRSTENDCT3_VAL                (ADCRSTSTCT3_VAL+ADCRESET_DELAY)
#define ALED1CONVST_VAL                 (ADCRSTENDCT3_VAL+2)
#define ALED1CONVEND_VAL                (ALED1CONVST_VAL+CONV_DELTA-1)
#define PDNCYCLESTC_VAL                 (ALED1CONVEND_VAL+(200*AFECLK)/(CLKDIV_PRF_RATIO*1000000))
#define PDNCYCLEENDC_VAL                (PRP - (200 * AFECLK) / (CLKDIV_PRF_RATIO * 1000000))
#define PROG_TG_STC_VAL                 (0x000000ul)
#define PROG_TG_ENDC_VAL                (0x000000ul)

/* 时序寄存器掩码（24 位有效） */
#define TIME_REG_MASK                   0x00FFFFFF

/* 枚举类型定义 */
typedef enum {
    TIMER_ENABLE  = (0x000100ul),   /* 定时器使能 (bit8=1) */
    TIMER_DISABLE = (0x000000ul)    /* 定时器禁用 */
} afe4404_timer_t;

typedef enum {
    SEPGAIN_DISABLE = (0x00000000)  /* 禁用独立增益 */
} afe4404_sepgain_t;

/* CF LED 枚举（对应 TIA_GAIN 寄存器的 CF_LED1/CF_LED2 字段，3 位） */
typedef enum {
    CF_LED_2_5P   = 0x01,   /* 2.5pF */
    CF_LED_5P     = 0x02,   /* 5pF */
    CF_LED_7_5P   = 0x03,   /* 7.5pF */
    CF_LED_10P    = 0x04,   /* 10pF */
    CF_LED_17_5P  = 0x05,   /* 17.5pF */
    CF_LED_20P    = 0x06,   /* 20pF */
    CF_LED_22_5P  = 0x07    /* 22.5pF */
} afe4404_cf_led_t;

/* RF LED 枚举（对应 TIA_GAIN 寄存器的 RF_LED1/RF_LED2 字段，3 位） */
typedef enum {
    RF_LED_500K   = 0x00,
    RF_LED_250K   = 0x01,
    RF_LED_100K   = 0x02,
    RF_LED_50K    = 0x03,
    RF_LED_25K    = 0x04,
    RF_LED_10K    = 0x05,
    RF_LED_1M     = 0x06,
    RF_LED_2M     = 0x07
} afe4404_rf_led_t;

/* AMB DAC 电流枚举（写入 AMB_DAC_REG 的低 4 位） */
typedef enum {
    AMBDAC_000uA = 0,
    AMBDAC_047uA,
    AMBDAC_093uA,
    AMBDAC_140uA,
    AMBDAC_187uA,
    AMBDAC_233uA,
    AMBDAC_280uA,
    AMBDAC_327uA,
    AMBDAC_373uA,
    AMBDAC_420uA,
    AMBDAC_467uA,
    AMBDAC_513uA,
    AMBDAC_560uA,
    AMBDAC_607uA,
    AMBDAC_653uA,
    AMBDAC_700uA
} afe4404_ambdac_t;

/* 采样数据结构 */
typedef struct {
    int32_t led_val[3];    /* [0]=LED1, [1]=LED2, [2]=LED3 */
    int32_t aled_val[3];   /* 环境光补偿值（未使用） */
    int32_t dled_val[3];   /* 差值（未使用） */
} afe4404_sample_data_t;

/*==============================================================================
 * API 函数声明
 *============================================================================*/
void afe4404_sw_reset(uint8_t afe4404_num);
void afe4404_timer_reset(uint8_t afe4404_num);
void afe4404_timer_handle(afe4404_timer_t opera, uint8_t afe4404_num);
void afe4404_load_timing_conf(uint8_t afe4404_num);
void afe4404_set_ambdac(afe4404_ambdac_t val, uint8_t afe4404_num);
void afe4404_osc_enable(uint8_t afe4404_num);
void afe4404_set_ave_num(uint32_t val, uint8_t afe4404_num);
void afe4404_set_led_range(uint32_t range, uint8_t afe4404_num);
void afe4404_set_cf_led(afe4404_cf_led_t val, uint8_t afe4404_num);
void afe4404_set_rf_led(afe4404_rf_led_t val, uint8_t afe4404_num);
void afe4404_set_led1_curr(uint8_t val, uint8_t afe4404_num);
void afe4404_set_led2_curr(uint8_t val, uint8_t afe4404_num);
void afe4404_set_led3_curr(uint8_t val, uint8_t afe4404_num);
void afe4404_reg_wr(uint8_t reg_addr, uint32_t val, uint8_t afe4404_num);
void afe4404_reg_rd(uint8_t reg_addr, uint32_t *p_val, uint8_t afe4404_num);
void afe4404_reg_wr_msk(uint8_t addr, uint32_t data, uint32_t msk, uint8_t afe4404_num);
void afe4404_reg_dump(uint32_t *p_reg_arr, uint16_t *p_dat_len, uint8_t afe4404_num);
void afe4404_get_sample_data(afe4404_sample_data_t *p_data, uint8_t afe4404_num);
void afe4404_gpio_init(uint8_t afe4404_num);
void afe4404_init(uint8_t afe4404_num);

/* 外部 I2C 总线实例声明（定义在 AFE4404.c 中） */
extern iic_bus_t AFE4404_dev1;
extern iic_bus_t AFE4404_dev2;

#endif /* _AFE4404_H_ */