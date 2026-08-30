#ifndef __UART_H__
#define __UART_H__

#include <gd32f30x.h>

void  uart1_init (void);
void uart1_send_string(uint8_t *str);
void uart1_send_data(uint8_t *data, int len);
void uart1_send_byte(uint8_t ch);

#endif

