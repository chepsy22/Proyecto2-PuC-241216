/*
 * pwm.c
 */ 

#include "pwm.h"

// macro para candado de software
#define constrain(amt,low,high) ((amt)<(low)?(low):((amt)>(high)?(high):(amt)))

// conversion de adc a pwm
long map(long x, long in_min, long in_max, long out_min, long out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void pwm_init(void) {
// configura pines de motores como salida
    DDRB |= (1 << DDB1) | (1 << DDB2) | (1 << DDB3); 
    DDRD |= (1 << DDD3) | (1 << DDD6);               

// timer 1 a 16 bits para d9 y d10
    TCCR1A = (1 << COM1A1) | (1 << COM1B1) | (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11); 
    ICR1 = 39999; 

// timer 2 a 8 bits para d11 y d3
    TCCR2A = (1 << COM2A1) | (1 << COM2B1) | (1 << WGM21) | (1 << WGM20);
    TCCR2B = (1 << CS22) | (1 << CS21) | (1 << CS20); 

// timer 0 a 8 bits para d6
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS02) | (1 << CS00); 
}

void set_servo_angle(uint8_t servo_id, uint16_t adc_val) {
    uint16_t adc_seguro;

// ojo izq horiz
    if (servo_id == 1) {        
        adc_seguro = constrain(adc_val, 321, 652);
        OCR2A = map(adc_seguro, 0, 1023, 8, 34);
    } 
// ojo der horiz
    else if (servo_id == 2) {   
        adc_seguro = constrain(adc_val, 355, 877);
        OCR1B = map(adc_seguro, 0, 1023, 1000, 4400);
    } 
// ojo izq vert
    else if (servo_id == 3) {   
        adc_seguro = constrain(adc_val, 171, 1023);
        OCR1A = map(adc_seguro, 0, 1023, 1000, 4400);
    } 
// ojo der vert
    else if (servo_id == 4) {   
        adc_seguro = constrain(adc_val, 0, 842);
        OCR0A = map(adc_seguro, 0, 1023, 8, 34);
    } 
// parpados
    else if (servo_id == 5) {   
        adc_seguro = constrain(adc_val, 0, 1023);
        OCR2B = map(adc_seguro, 0, 1023, 8, 34);
    }
}