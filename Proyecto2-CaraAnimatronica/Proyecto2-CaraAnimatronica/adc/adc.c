/*
 * adc.c
 */ 

#define F_CPU 16000000UL 

#include "adc.h"
#include <util/delay.h> 

void adc_init(void) {
// voltaje de referencia avcc a 5v
    ADMUX = (1 << REFS0); 
// habilita adc y configura prescaler a 128
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t adc_read(uint8_t channel) {
// limpia los ultimos 4 bits y asigna el canal
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); 
    
// retardo para estabilizar el capacitor interno
    _delay_us(10);
    
// lectura de descarte para limpiar el canal
    ADCSRA |= (1 << ADSC); 
    while(ADCSRA & (1 << ADSC)); 
    
// lectura real de datos
    ADCSRA |= (1 << ADSC); 
    while(ADCSRA & (1 << ADSC)); 
    
    return ADC;
}

uint8_t map_adc_to_angle(uint16_t adc_val) {
// mapea lectura a grados
    return (uint8_t)(((uint32_t)adc_val * 180) / 1023);
}