#ifndef UART_H
#define UART_H

#include <stdint.h>

/*
 * Enkel, blokkerende UART-driver for USART0 på ATmega328P.
 * TX = PD1 (D1), RX = PD0 (D0). Rammeformat 8N1.
 */

void    uart_init(uint32_t baud);
void    uart_putc(char c);
void    uart_puts(const char *s);
void    uart_print_int(int32_t value);
void    uart_print_hex8(uint8_t value);   /* skriver "0x" + to heks-sifre */
void    uart_newline(void);               /* skriver "\r\n" */

uint8_t uart_available(void);             /* 1 hvis en byte venter i RX */
char    uart_getc(void);                  /* venter til en byte er mottatt */

#endif /* UART_H */
