/*
    \file  gd32g5x3_init.c
*/
/*
    Copyright (c) 2026, GigaDevice Semiconductor Inc.

    All rights reserved.

    Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice,
       this list of conditions and the following disclaimer in the documentation
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors
       may be used to endorse or promote products derived from this software without
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
OF SUCH DAMAGE.
*/

#include "gd32g5x3_init.h"
#include "gd32g5x3_it.h"

/* External Includes*/
/* user code [External Includes] begin */

/* user code [External Includes] end */

/* Private Type Definitions */
/* user code [Private Type Definitions] begin */

/* user code [Private Type Definitions] end */

/* Private Macros */
/* user code [Private Macros] begin */

/* user code [Private Macros] end */

/* Private Constants */
/* user code [Private Constants] begin */

/* user code [Private Constants] end */

/* Private Variables */
/* user code [Private Variables] begin */

/* user code [Private Variables] end */

/* Private Function Declaration */
/* user code [Private Function Declaration] begin */

/* user code [Private Function Declaration] end */

/* Extern Variables */
/* user code [Extern Variables] begin */

/* user code [Extern Variables] end */

/*!
    \brief      SYSTEM initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_system_init(void)
{
    /* user code [system_init local 0] begin */

    /* user code [system_init local 0] end */

    rcu_periph_clock_enable(RCU_SYSCFG);
    nvic_priority_group_set(NVIC_PRIGROUP_PRE4_SUB0);
    systick_clksource_set(SYSTICK_CLKSOURCE_HCLK);

    /* FreeRTOS 要求 PendSV 和 SysTick 使用最低优先级 (15) */
    /* 其他异常保持默认优先级 */
    nvic_exception_irq_enable(MemoryManagement_IRQn, 0, 0);
    nvic_exception_irq_enable(BusFault_IRQn, 0, 0);
    nvic_exception_irq_enable(UsageFault_IRQn, 0, 0);
    nvic_exception_irq_enable(SVCall_IRQn, 0, 0);
    nvic_exception_irq_enable(DebugMonitor_IRQn, 0, 0);
    nvic_exception_irq_enable(PendSV_IRQn, 15, 0);   /* 最低优先级 */
    nvic_exception_irq_enable(SysTick_IRQn, 15, 0);  /* 最低优先级 */

    /* user code [system_init local 1] begin */

    /* user code [system_init local 1] end */
}

/*!
    \brief      CLOCK initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_clock_init(void)
{
    /* user code [clock_init local 0] begin */

    /* user code [clock_init local 0] end */

    rcu_osci_on(RCU_IRC8M);
    while (rcu_osci_stab_wait(RCU_IRC8M) != SUCCESS);
    rcu_irc8m_adjust_value_set(16U);

    rcu_pll_source_config(RCU_PLLSRC_IRC8M);
    rcu_pll_config((1U), (16U), (2U), (2U), (2U));
    rcu_pll_clock_output_enable(RCU_PLLP);
    fmc_wscnt_set(FMC_WAIT_STATE_3);
    rcu_system_clock_source_config(RCU_CKSYSSRC_PLLP);
    rcu_osci_on(RCU_PLL_CK);
    while (rcu_osci_stab_wait(RCU_PLL_CK) != SUCCESS);

    rcu_ahb_clock_config(RCU_AHB_CKSYS_DIV1);
    rcu_apb1_clock_config(RCU_APB1_CKAHB_DIV1);
    rcu_apb2_clock_config(RCU_APB2_CKAHB_DIV1);
    rcu_apb3_clock_config(RCU_APB3_CKAHB_DIV1);

    rcu_usart_clock_config(IDX_USART0, RCU_USARTSRC_APB);

    rcu_osci_bypass_mode_disable(RCU_HXTAL);
    rcu_osci_bypass_mode_disable(RCU_LXTAL);
    rcu_hxtal_clock_monitor_disable();
    rcu_lxtal_clock_monitor_disable();

    /* update SystemCoreClock value */
    SystemCoreClockUpdate();

//    /* setup systick timer for 1000Hz interrupts */
//    if (SysTick_Config(SystemCoreClock / 1000U))
//    {
//        /* capture error */
//        while (1);
//    }

    /* user code [clock_init local 1] begin */

    /* user code [clock_init local 1] end */
}

/*!
    \brief      GPIO initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
//void msd_gpio_init(void)
//{
//    /* user code [gpio_init local 0] begin */

//    /* user code [gpio_init local 0] end */

//    rcu_periph_clock_enable(RCU_GPIOC);
//    rcu_periph_clock_enable(RCU_GPIOB);
//    rcu_periph_clock_enable(RCU_GPIOA);

//    gpio_bit_reset(AFE_RST_1_B3_GPIO_PORT, AFE_RST_1_B3_PIN);
//    gpio_mode_set(AFE_RST_1_B3_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, AFE_RST_1_B3_PIN);
//    gpio_output_options_set(AFE_RST_1_B3_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, AFE_RST_1_B3_PIN);

//    gpio_bit_reset(AFE_RST_2_C4_GPIO_PORT, AFE_RST_2_C4_PIN);
//    gpio_mode_set(AFE_RST_2_C4_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, AFE_RST_2_C4_PIN);
//    gpio_output_options_set(AFE_RST_2_C4_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, AFE_RST_2_C4_PIN);

//    gpio_bit_reset(SENSOR_SDA_2_B2_GPIO_PORT, SENSOR_SDA_2_B2_PIN);
//    gpio_mode_set(SENSOR_SDA_2_B2_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_SDA_2_B2_PIN);
//    gpio_output_options_set(SENSOR_SDA_2_B2_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, SENSOR_SDA_2_B2_PIN);

//    gpio_bit_reset(SENSOR_SCL_1_B5_GPIO_PORT, SENSOR_SCL_1_B5_PIN);
//    gpio_mode_set(SENSOR_SCL_1_B5_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_SCL_1_B5_PIN);
//    gpio_output_options_set(SENSOR_SCL_1_B5_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, SENSOR_SCL_1_B5_PIN);

//    gpio_bit_reset(AFE_DRDY_1_B4_GPIO_PORT, AFE_DRDY_1_B4_PIN);
//    gpio_mode_set(AFE_DRDY_1_B4_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, AFE_DRDY_1_B4_PIN);
//    gpio_output_options_set(AFE_DRDY_1_B4_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, AFE_DRDY_1_B4_PIN);

//    gpio_bit_reset(WORK_STAUS_B7_GPIO_PORT, WORK_STAUS_B7_PIN);
//    gpio_mode_set(WORK_STAUS_B7_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, WORK_STAUS_B7_PIN);
//    gpio_output_options_set(WORK_STAUS_B7_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, WORK_STAUS_B7_PIN);

//    gpio_bit_reset(SENSOR_SDA_1_B6_GPIO_PORT, SENSOR_SDA_1_B6_PIN);
//    gpio_mode_set(SENSOR_SDA_1_B6_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_SDA_1_B6_PIN);
//    gpio_output_options_set(SENSOR_SDA_1_B6_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, SENSOR_SDA_1_B6_PIN);

//    gpio_bit_reset(SENSOR_SCL_2_B1_GPIO_PORT, SENSOR_SCL_2_B1_PIN);
//    gpio_mode_set(SENSOR_SCL_2_B1_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_SCL_2_B1_PIN);
//    gpio_output_options_set(SENSOR_SCL_2_B1_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, SENSOR_SCL_2_B1_PIN);

//    gpio_bit_reset(AFE_DRDY_2_B0_GPIO_PORT, AFE_DRDY_2_B0_PIN);
//    gpio_mode_set(AFE_DRDY_2_B0_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, AFE_DRDY_2_B0_PIN);
//    gpio_output_options_set(AFE_DRDY_2_B0_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, AFE_DRDY_2_B0_PIN);

//    /* user code [gpio_init local 1] begin */

//    /* user code [gpio_init local 1] end */
//}
void msd_gpio_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOA);

    /* AFE ��λ���ţ����������Ĭ�ϸߵ�ƽ */
    gpio_mode_set(AFE_RST_1_B3_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, AFE_RST_1_B3_PIN);
    gpio_output_options_set(AFE_RST_1_B3_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, AFE_RST_1_B3_PIN);
    gpio_bit_set(AFE_RST_1_B3_GPIO_PORT, AFE_RST_1_B3_PIN);  // �����ߣ��������⸴λ

    gpio_mode_set(AFE_RST_2_C4_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, AFE_RST_2_C4_PIN);
    gpio_output_options_set(AFE_RST_2_C4_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, AFE_RST_2_C4_PIN);
    gpio_bit_set(AFE_RST_2_C4_GPIO_PORT, AFE_RST_2_C4_PIN);

    /* AFE DRDY ���ţ�����ģʽ�����������ⲿ������ */
    gpio_mode_set(AFE_DRDY_1_B4_GPIO_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, AFE_DRDY_1_B4_PIN);
    gpio_mode_set(AFE_DRDY_2_B0_GPIO_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, AFE_DRDY_2_B0_PIN);

    /* I2C ���ţ���©��������ڲ����������ⲿ�������裩 */
    gpio_mode_set(SENSOR_SDA_2_B2_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_SDA_2_B2_PIN);
    gpio_output_options_set(SENSOR_SDA_2_B2_GPIO_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_100_220MHZ, SENSOR_SDA_2_B2_PIN);
    gpio_bit_set(SENSOR_SDA_2_B2_GPIO_PORT, SENSOR_SDA_2_B2_PIN);  // ���иߵ�ƽ

    gpio_mode_set(SENSOR_SCL_1_B5_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_SCL_1_B5_PIN);
    gpio_output_options_set(SENSOR_SCL_1_B5_GPIO_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_100_220MHZ, SENSOR_SCL_1_B5_PIN);
    gpio_bit_set(SENSOR_SCL_1_B5_GPIO_PORT, SENSOR_SCL_1_B5_PIN);

    gpio_mode_set(SENSOR_SDA_1_B6_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_SDA_1_B6_PIN);
    gpio_output_options_set(SENSOR_SDA_1_B6_GPIO_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_100_220MHZ, SENSOR_SDA_1_B6_PIN);
    gpio_bit_set(SENSOR_SDA_1_B6_GPIO_PORT, SENSOR_SDA_1_B6_PIN);

    gpio_mode_set(SENSOR_SCL_2_B1_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SENSOR_SCL_2_B1_PIN);
    gpio_output_options_set(SENSOR_SCL_2_B1_GPIO_PORT, GPIO_OTYPE_OD, GPIO_OSPEED_100_220MHZ, SENSOR_SCL_2_B1_PIN);
    gpio_bit_set(SENSOR_SCL_2_B1_GPIO_PORT, SENSOR_SCL_2_B1_PIN);

    /* ����״ָ̬ʾ�ƣ�������� */
    gpio_mode_set(WORK_STAUS_B7_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, WORK_STAUS_B7_PIN);
    gpio_output_options_set(WORK_STAUS_B7_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, WORK_STAUS_B7_PIN);
    gpio_bit_reset(WORK_STAUS_B7_GPIO_PORT, WORK_STAUS_B7_PIN);  // ��ʼϨ��
}
/*!
    \brief      GPIO deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_gpio_deinit(void)
{
    /* user code [gpio_deinit local 0] begin */

    /* user code [gpio_deinit local 0] end */

    rcu_periph_clock_disable(RCU_GPIOC);
    rcu_periph_clock_disable(RCU_GPIOB);
    rcu_periph_clock_disable(RCU_GPIOA);

    /* user code [gpio_deinit local 1] begin */

    /* user code [gpio_deinit local 1] end */
}

/*!
    \brief      TIMER2 initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_timer2_init(void)
{
    /* user code [timer2_init local 0] begin */

    /* user code [timer2_init local 0] end */

    timer_parameter_struct timer2_parameter;

    rcu_periph_clock_enable(RCU_TIMER2);

    timer_struct_para_init(&timer2_parameter);

    timer_adjustment_mode_config(TIMER2, DISABLE);
    timer_auto_reload_shadow_disable(TIMER2);
    timer_upif_backup_config(TIMER2, DISABLE);
    timer_master_slave_mode_config(TIMER2, TIMER_MASTER_SLAVE_MODE_DISABLE);
    timer_master_output0_trigger_source_select(TIMER2, TIMER_TRI_OUT0_SRC_RESET);
    timer2_parameter.prescaler = 63;
    timer2_parameter.alignedmode = TIMER_COUNTER_EDGE;
    timer2_parameter.counterdirection = TIMER_COUNTER_UP;
    timer2_parameter.period = 9999;
    timer2_parameter.clockdivision = TIMER_CKDIV_DIV1;
    timer_init(TIMER2, &timer2_parameter);

    timer_internal_clock_config(TIMER2);

    /* 优先级 5，兼容 FreeRTOS API 调用 */
    nvic_irq_enable(TIMER2_IRQn, 5, 0);
		
		/* ʹ�� TIM2 �ĸ����ж� */
timer_interrupt_enable(TIMER2, TIMER_INT_UP);

/* ���� TIM2 ������ */
timer_enable(TIMER2);

    /* user code [timer2_init local 1] begin */

    /* user code [timer2_init local 1] end */
}

/*!
    \brief      TIMER2 deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_timer2_deinit(void)
{
    /* user code [timer2_deinit local 0] begin */

    /* user code [timer2_deinit local 0] end */
    timer_deinit(TIMER2);

    rcu_periph_clock_disable(RCU_TIMER2);

    /* user code [timer2_deinit local 1] begin */

    /* user code [timer2_deinit local 1] end */
}

/*!
    \brief      USART0 initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_usart0_init(void)
{
    /* user code [usart0_init local 0] begin */

    /* user code [usart0_init local 0] end */

    rcu_periph_clock_enable(RCU_USART0);

    gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_10);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_10);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, GPIO_PIN_10);
    gpio_input_filter_set(GPIOA, GPIO_ISPERIOD(0), GPIO_IFTYPE_ASYNC, GPIO_PIN_10);

    gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_9);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, GPIO_PIN_9);
    gpio_input_filter_set(GPIOA, GPIO_ISPERIOD(0), GPIO_IFTYPE_ASYNC, GPIO_PIN_9);

    usart_baudrate_set(USART0, 115200);
    usart_word_length_set(USART0, USART_WL_8BIT);
    usart_parity_config(USART0, USART_PM_NONE);
    usart_stop_bit_set(USART0, USART_STB_1BIT);
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
    usart_receiver_timeout_disable(USART0);
    usart_oversample_config(USART0, USART_OVSMOD_16);
    usart_sample_bit_config(USART0, USART_OSB_3BIT);
    usart_fifo_disable(USART0);
    usart_overrun_disable(USART0);
    usart_reception_error_dma_disable(USART0);
    usart_data_first_config(USART0, USART_MSBF_LSB);
    usart_invert_config(USART0, USART_TXPIN_DISABLE);
    usart_invert_config(USART0, USART_RXPIN_DISABLE);
    usart_invert_config(USART0, USART_DINV_DISABLE);
    usart_invert_config(USART0, USART_SWAP_DISABLE);
    usart_enable(USART0);

    /* user code [usart0_init local 1] begin */

    /* user code [usart0_init local 1] end */
}

void msd_usart1_init(void)
{
    /* user code [usart0_init local 0] begin */

    /* user code [usart0_init local 0] end */

    rcu_periph_clock_enable(RCU_USART1);

    gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_3);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_3);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, GPIO_PIN_3);
    gpio_input_filter_set(GPIOA, GPIO_ISPERIOD(0), GPIO_IFTYPE_ASYNC, GPIO_PIN_3);

    gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_2);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_2);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_85MHZ, GPIO_PIN_2);
    gpio_input_filter_set(GPIOA, GPIO_ISPERIOD(0), GPIO_IFTYPE_ASYNC, GPIO_PIN_2);

    usart_baudrate_set(USART1, 115200);
    usart_word_length_set(USART1, USART_WL_8BIT);
    usart_parity_config(USART1, USART_PM_NONE);
    usart_stop_bit_set(USART1, USART_STB_1BIT);
    usart_receive_config(USART1, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART1, USART_TRANSMIT_ENABLE);
    usart_receiver_timeout_disable(USART1);
    usart_oversample_config(USART1, USART_OVSMOD_16);
    usart_sample_bit_config(USART1, USART_OSB_3BIT);
    usart_fifo_disable(USART1);
    usart_overrun_disable(USART1);
    usart_reception_error_dma_disable(USART1);
    usart_data_first_config(USART1, USART_MSBF_LSB);
    usart_invert_config(USART1, USART_TXPIN_DISABLE);
    usart_invert_config(USART1, USART_RXPIN_DISABLE);
    usart_invert_config(USART1, USART_DINV_DISABLE);
    usart_invert_config(USART1, USART_SWAP_DISABLE);
    usart_enable(USART1);

    /* user code [usart0_init local 1] begin */
    usart_interrupt_enable(USART1, USART_INT_RBNE);  /* 接收缓冲区非空中断 */
    nvic_irq_enable(USART1_IRQn, 5, 1);  /* 优先级5，兼容 FreeRTOS API 调用 */
    /* user code [usart0_init local 1] end */
}
/*!
    \brief      USART0 deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_usart0_deinit(void)
{
    /* user code [usart0_deinit local 0] begin */

    /* user code [usart0_deinit local 0] end */
    usart_deinit(USART0);

    rcu_periph_clock_disable(RCU_USART0);

    /* user code [usart0_deinit local 1] begin */

    /* user code [usart0_deinit local 1] end */
}

/* user code [Public Functions Implementations] begin */

/* user code [Public Functions Implementations] end */

/* user code [Private Functions Implementations] begin */

/* user code [Private Functions Implementations] end */
