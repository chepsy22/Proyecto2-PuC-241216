/*
 * adc.h
 * Descripción: Lectura de potenciometros para control manual
 */ 

#ifndef adc_H_
#define adc_H_

#include <avr/io.h>
#include <stdint.h>

// inicializa adc
void adc_init(void);

// lee un canal específico (0 a 4 para los pines A0 a A4)
uint16_t adc_read(uint8_t channel);

// convierte la lectura (0-1023) a grados (0-180)
uint8_t map_adc_to_angle(uint16_t adc_val);

#endif /* adc_H_ */