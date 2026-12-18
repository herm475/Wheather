#include "twi.h"

#include <avr/io.h>
#include <util/twi.h>   /* statuskoder: TW_START, TW_MT_SLA_ACK, ... */

#define TWI_TIMEOUT 0xFFFFu   /* antall løkkerunder før vi gir opp */

/* Venter til TWINT settes. Returnerer 0 ved timeout. */
static uint8_t twi_wait(void)
{
    uint16_t n = TWI_TIMEOUT;

    while (!(TWCR & (1 << TWINT))) {
        if (--n == 0) {
            return 0;
        }
    }
    return 1;
}

void twi_init(uint32_t scl_hz)
{
    /* SCL = F_CPU / (16 + 2 * TWBR * prescaler). Prescaler = 1.
     * 16 MHz og 100 kHz gir TWBR = 72. */
    TWSR = 0;   /* TWPS1:0 = 0 -> prescaler 1 */
    TWBR = (uint8_t)(((F_CPU / scl_hz) - 16UL) / 2UL);
    TWCR = (1 << TWEN);
}

twi_status_t twi_start(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    if (!twi_wait()) {
        return TWI_ERR_TIMEOUT;
    }

    uint8_t st = TW_STATUS;
    if (st != TW_START && st != TW_REP_START) {
        return TWI_ERR_START;
    }
    return TWI_OK;
}

twi_status_t twi_write_addr(uint8_t addr_rw)
{
    TWDR = addr_rw;
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait()) {
        return TWI_ERR_TIMEOUT;
    }

    switch (TW_STATUS) {
    case TW_MT_SLA_ACK:
    case TW_MR_SLA_ACK:
        return TWI_OK;
    case TW_MT_SLA_NACK:
    case TW_MR_SLA_NACK:
        return TWI_ERR_NACK;
    default:
        return TWI_ERR_BUS;
    }
}

twi_status_t twi_write(uint8_t data)
{
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait()) {
        return TWI_ERR_TIMEOUT;
    }

    switch (TW_STATUS) {
    case TW_MT_DATA_ACK:
        return TWI_OK;
    case TW_MT_DATA_NACK:
        return TWI_ERR_NACK;
    default:
        return TWI_ERR_BUS;
    }
}

twi_status_t twi_read_ack(uint8_t *data)
{
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    if (!twi_wait()) {
        return TWI_ERR_TIMEOUT;
    }
    if (TW_STATUS != TW_MR_DATA_ACK) {
        return TWI_ERR_BUS;
    }
    *data = TWDR;
    return TWI_OK;
}

twi_status_t twi_read_nack(uint8_t *data)
{
    TWCR = (1 << TWINT) | (1 << TWEN);   /* TWEA = 0 -> NACK etter byten */
    if (!twi_wait()) {
        return TWI_ERR_TIMEOUT;
    }
    if (TW_STATUS != TW_MR_DATA_NACK) {
        return TWI_ERR_BUS;
    }
    *data = TWDR;
    return TWI_OK;
}

void twi_stop(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);

    /* TWSTO nullstilles av maskinvaren når STOP er sendt. */
    uint16_t n = TWI_TIMEOUT;
    while ((TWCR & (1 << TWSTO)) && --n) {
    }
}

uint8_t twi_probe(uint8_t addr)
{
    uint8_t found = 0;

    if (twi_start() == TWI_OK) {
        found = (twi_write_addr(TWI_WRITE(addr)) == TWI_OK);
    }
    twi_stop();
    return found;
}
