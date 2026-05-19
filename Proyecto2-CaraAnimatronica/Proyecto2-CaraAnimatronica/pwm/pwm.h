/*
 * pwm.h
 */ 
#ifndef PWM_H_
#define PWM_H_

#include <avr/io.h>
#include <stdint.h>

void pwm_init(void);

void set_servo_angle(uint8_t servo_id, uint16_t adc_val);

#endif /* PWM_H_ */