#include <gd32f30x.h>
#include "uart.h"

static uint8_t uart1_recv_buff[100];
static uint8_t uart1_recv_index = 0;

void uart1_init(void)
{
    /* 使能 GPIOA 时钟 */
    rcu_periph_clock_enable(RCU_GPIOA);
    /* 使能 USART1 时钟 */
    rcu_periph_clock_enable(RCU_USART1);

    /* PA2 配置为复用推挽输出 (USART1_TX) */
    gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2);
    /* PA3 配置为浮空输入 (USART1_RX) */
    gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_3);

    /* USART1 去初始化 */
    usart_deinit(USART1);
    /* 波特率 115200 */
    usart_baudrate_set(USART1, 115200);
    /* 接收使能 */
    usart_receive_config(USART1, USART_RECEIVE_ENABLE);
    /* 发送使能 */
    usart_transmit_config(USART1, USART_TRANSMIT_ENABLE);
    /* 使能 USART1 */
    usart_enable(USART1);

    /* 中断配置（如需接收中断） */
    nvic_irq_enable(USART1_IRQn, 0, 0);
    usart_interrupt_enable(USART1, USART_INT_RBNE);
}

void uart1_send_byte(uint8_t ch)
{
    usart_data_transmit(USART1, ch);
    while(RESET == usart_flag_get(USART1, USART_FLAG_TBE));
}

void uart1_send_string(uint8_t *str)
{
    while (*str) {
        uart1_send_byte(*str++);
    }
}

void uart1_send_data(uint8_t *data, int len)
{
    int i;  
    for ( i = 0; i < len; i++) {
        uart1_send_byte(data[i]);
    }
}



/* USART1 中断服务函数 */
void USART1_IRQHandler(void)
{
    (void)uart1_recv_buff; 
    if (RESET != usart_interrupt_flag_get(USART1, USART_INT_FLAG_RBNE)) {
        uint8_t ch = usart_data_receive(USART1);
        if (uart1_recv_index < sizeof(uart1_recv_buff)) {
            uart1_recv_buff[uart1_recv_index++] = ch;
        }
    }
}
