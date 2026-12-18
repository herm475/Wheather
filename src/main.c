/*
 * Fase 1 og 2: UART-debugging og I2C-skanner.
 *
 * Skriver "Hello" over UART (9600 baud), skanner deretter I2C-bussen
 * hvert 5. sekund og lister alle adresser som svarer.
 * HTU21D skal dukke opp på 0x40. LED på D13 blinker mens programmet kjører.
 *
 * F_CPU settes av PlatformIO (board = uno -> 16 MHz).
 */
#include <avr/io.h>
#include <util/delay.h>

#include "twi.h"
#include "uart.h"

#define HTU21D_ADDR 0x40

static void i2c_scan(void)
{
    uint8_t count = 0;
    uint8_t htu_found = 0;

    uart_puts("Skanner I2C-bussen...");
    uart_newline();

    /* 0x00-0x07 og 0x78-0x7F er reservert i I2C-standarden. */
    for (uint8_t addr = 0x08; addr < 0x78; addr++) {
        if (twi_probe(addr)) {
            uart_puts("  Fant enhet: ");
            uart_print_hex8(addr);
            if (addr == HTU21D_ADDR) {
                uart_puts(" (HTU21D)");
                htu_found = 1;
            }
            uart_newline();
            count++;
        }
    }

    uart_puts("Antall enheter: ");
    uart_print_int(count);
    uart_newline();

    if (!htu_found) {
        uart_puts("HTU21D ikke funnet. Sjekk SDA=A4, SCL=A5, 3.3V og GND.");
        uart_newline();
    }
    uart_newline();
}

int main(void)
{
    DDRB |= (1 << DDB5);   /* LED på D13 som utgang */

    uart_init(9600);
    twi_init(TWI_FREQ_STANDARD);

    uart_puts("Hello");
    uart_newline();

    while (1) {
        PORTB ^= (1 << PORTB5);
        i2c_scan();
        _delay_ms(5000);
    }
}
