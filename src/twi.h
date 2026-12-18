#ifndef TWI_H
#define TWI_H

#include <stdint.h>

/*
 * Blokkerende I2C/TWI-master-driver for ATmega328P.
 * SDA = PC4 (A4), SCL = PC5 (A5). Krever pull-up-motstander på bussen
 * (HTU21D-kortet har dem innebygd).
 *
 * Alle funksjoner som venter på maskinvaren har en timeout, så en
 * feilkoblet buss låser ikke programmet.
 */

#define TWI_FREQ_STANDARD 100000UL

/* 7-bits adresse -> adressebyte med R/W-bit */
#define TWI_WRITE(addr) ((uint8_t)((addr) << 1))
#define TWI_READ(addr)  ((uint8_t)(((addr) << 1) | 1u))

typedef enum {
    TWI_OK = 0,
    TWI_ERR_TIMEOUT,   /* maskinvaren svarte ikke (TWINT ble aldri satt) */
    TWI_ERR_START,     /* START/repeated START ble ikke sendt */
    TWI_ERR_NACK,      /* slaven svarte NACK på adresse eller data */
    TWI_ERR_BUS        /* annen uventet status (f.eks. tapt arbitrasjon) */
} twi_status_t;

void         twi_init(uint32_t scl_hz);

twi_status_t twi_start(void);                 /* START eller repeated START */
twi_status_t twi_write_addr(uint8_t addr_rw); /* adressebyte, bruk TWI_WRITE/TWI_READ */
twi_status_t twi_write(uint8_t data);         /* databyte til slave */
twi_status_t twi_read_ack(uint8_t *data);     /* les byte, svar ACK (flere kommer) */
twi_status_t twi_read_nack(uint8_t *data);    /* les siste byte, svar NACK */
void         twi_stop(void);

/* Sjekker om en enhet svarer på 7-bits adresse. Returnerer 1 hvis ACK. */
uint8_t      twi_probe(uint8_t addr);

#endif /* TWI_H */
