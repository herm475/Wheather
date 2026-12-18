#include "uart.h"

#include <avr/io.h>

void uart_init(uint32_t baud)
{
    /* Normal hastighet (U2X0 = 0): UBRR = F_CPU / (16 * baud) - 1, avrundet. */
    uint16_t ubrr = (uint16_t)((F_CPU + 8UL * baud) / (16UL * baud) - 1UL);

    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;
    UCSR0A = 0;

    UCSR0B = (1 << RXEN0) | (1 << TXEN0);    /* slå på mottaker og sender */
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  /* 8 databit, ingen paritet, 1 stoppbit */
}

void uart_putc(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) {
        /* vent til senderegisteret er tomt */
    }
    UDR0 = (uint8_t)c;
}

void uart_puts(const char *s)
{
    while (*s) {
        uart_putc(*s++);
    }
}

void uart_newline(void)
{
    uart_putc('\r');
    uart_putc('\n');
}

void uart_print_int(int32_t value)
{
    char buf[11];   /* nok til 10 sifre i en uint32_t */
    uint8_t i = 0;
    uint32_t u;

    if (value < 0) {
        uart_putc('-');
        u = (uint32_t)(-(value + 1)) + 1u;   /* trygt også for INT32_MIN */
    } else {
        u = (uint32_t)value;
    }

    do {
        buf[i++] = (char)('0' + (u % 10u));
        u /= 10u;
    } while (u != 0u);

    while (i > 0) {
        uart_putc(buf[--i]);
    }
}

void uart_print_hex8(uint8_t value)
{
    static const char hex[] = "0123456789ABCDEF";

    uart_putc('0');
    uart_putc('x');
    uart_putc(hex[value >> 4]);
    uart_putc(hex[value & 0x0F]);
}

uint8_t uart_available(void)
{
    return (UCSR0A & (1 << RXC0)) ? 1u : 0u;
}

char uart_getc(void)
{
    while (!uart_available()) {
        /* vent på mottatt byte */
    }
    return (char)UDR0;
}
