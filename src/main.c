#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    DDRB |= (1 << DDB5);          // PB5 som utgang
    while (1) {
        PORTB ^= (1 << PORTB5);   // toggle LED
        _delay_ms(2000);
    }
}