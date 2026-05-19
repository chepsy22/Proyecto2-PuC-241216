/*
 * Proyecto2.c
 *
 * Created: 18/05/2026
 * Author: Jose Carlos Flores Rosales
 * Description: control de cara animatronica con uart y eeprom
 */
/****************************************/
// Encabezado (Libraries)
/****************************************/
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include <stdio.h>

#include "pwm/pwm.h"
#include "adc/adc.h"
#include "uart/uart.h"

// estados de la maquina
#define MODO_MANUAL 0
#define MODO_EEPROM 1
#define MODO_UART   2

// variables globales y banderas
volatile uint8_t estado_actual = MODO_MANUAL; 
uint16_t memoria_pose[5]; 
uint8_t slot_grabacion = 0;
uint8_t slot_reproduccion = 0;
uint8_t boton_accion_presionado = 0;

/****************************************/
// Function prototypes
/****************************************/
void setup_hardware_extra(void);
void uart_print_str(const char* str);

/****************************************/
// Main Function
/****************************************/
int main(void)
{
// inicializa perifericos
    pwm_init();
    adc_init(); 
    uart_init(9600); 
    setup_hardware_extra();
    
    uint8_t contador_impresion = 0; 
    
    while (1) 
    {
        switch(estado_actual) {
            
// modo manual y grabacion
            case MODO_MANUAL: {   
// mueve servos con las perillas
                for(uint8_t i = 0; i < 5; i++) {
                    uint16_t lectura = adc_read(i);
                    memoria_pose[i] = lectura; 
                    set_servo_angle(i + 1, lectura);
                }
                
// telemetria serial cada 500ms
                contador_impresion++;
                if (contador_impresion >= 25) { 
                    char buffer[50];
                    uart_print_str("\r\n--- NUEVA LECTURA ---\r\n");
                    for(uint8_t i = 0; i < 5; i++) {
                        sprintf(buffer, "valor actual de servo %d: %u\r\n", i + 1, memoria_pose[i]);
                        uart_print_str(buffer);
                    }
                    contador_impresion = 0; 
                }
                
// guardado en eeprom con boton d8
                if (!(PINB & (1 << PB0))) { 
                    if (!boton_accion_presionado) {
                        _delay_ms(50); 
                        
                        uint16_t direccion_eeprom = slot_grabacion * 10;
                        eeprom_write_block((const void*)&memoria_pose, (void*)direccion_eeprom, 10);
                        
// parpadeo indicador manual d4
                        PORTD &= ~(1 << PD4); _delay_ms(100); PORTD |= (1 << PD4);
                        
                        slot_grabacion++;
                        if (slot_grabacion > 3) slot_grabacion = 0;
                        
                        boton_accion_presionado = 1;
                    }
                } else {
                    boton_accion_presionado = 0; 
                }
                
                _delay_ms(20); 
                break;
            }  

// reproduccion desde eeprom
            case MODO_EEPROM: {
                if (!(PINB & (1 << PB0))) {
                    if (!boton_accion_presionado) {
                        _delay_ms(50); 
                        
                        uint16_t direccion_eeprom = slot_reproduccion * 10;
                        eeprom_read_block((void*)&memoria_pose, (const void*)direccion_eeprom, 10);
                        
// actualiza pwm con datos cargados
                        for(uint8_t i = 0; i < 5; i++) {
                            set_servo_angle(i + 1, memoria_pose[i]);
                        }
                        
                        slot_reproduccion++;
                        if (slot_reproduccion > 3) slot_reproduccion = 0;
                        
                        boton_accion_presionado = 1;
                    }
                } else {
                    boton_accion_presionado = 0;
                }
                break;
            }

// control por uart con expresiones reales
            case MODO_UART: {
                if (uart_receive_ready()) {
                    uint8_t comando = uart_read();
                    
// cara 1 mirada derecha
                    if (comando == '1') {       
                        set_servo_angle(1, 112);
                        set_servo_angle(2, 195);
                        set_servo_angle(3, 681);
                        set_servo_angle(4, 530);
                        set_servo_angle(5, 545);
                    }
// cara 2 mirada izquierda
                    else if (comando == '2') {  
                        set_servo_angle(1, 838); 
                        set_servo_angle(2, 799); 
                        set_servo_angle(3, 669); 
                        set_servo_angle(4, 540);   
                        set_servo_angle(5, 545); 
                    }
// cara 3 mirada abajo
                    else if (comando == '3') {  
                        set_servo_angle(1, 632); 
                        set_servo_angle(2, 639); 
                        set_servo_angle(3, 418); 
                        set_servo_angle(4, 1023); 
                        set_servo_angle(5, 546); 
                    }
// cara 4 mirada arriba
                    else if (comando == '4') {  
                        set_servo_angle(1, 452); 
                        set_servo_angle(2, 507); 
                        set_servo_angle(3, 835); 
                        set_servo_angle(4, 359); 
                        set_servo_angle(5, 545); 
                    }
                }
                break;
            }
        }
    }
    return 0; 
}

/****************************************/
// NON-Interrupt subroutines
/****************************************/

// imprime cadenas por uart
void uart_print_str(const char* str) {
    while (*str) {
        while (!(UCSR0A & (1<<UDRE0)));
        UDR0 = *str++;
    }
}

// configuracion de hardware adicional
void setup_hardware_extra(void) {
// leds indicadores como salida
    DDRD |= (1 << PD4) | (1 << PD5) | (1 << PD7); 

// boton modo d2 con pullup
    DDRD &= ~(1 << PD2); 
    PORTD |= (1 << PD2); 
    
// boton accion d8 con pullup
    DDRB &= ~(1 << PB0); 
    PORTB |= (1 << PB0); 

// interrupcion int0 por flanco bajada
    EICRA |= (1 << ISC01);
    EICRA &= ~(1 << ISC00);
    EIMSK |= (1 << INT0); 

// estado inicial led manual encendido
    PORTD |= (1 << PD4); 
    PORTD &= ~((1 << PD5) | (1 << PD7)); 

// habilita interrupciones globales
    sei(); 
}

/****************************************/
// Interrupt routines
/****************************************/

// isr para cambio de modo
ISR(INT0_vect) {
    _delay_ms(50); 
    if (!(PIND & (1 << PD2))) { 
        estado_actual++; 
        if (estado_actual > 2) {
            estado_actual = 0; 
        }

// limpia indicadores
        PORTD &= ~((1 << PD4) | (1 << PD5) | (1 << PD7)); 
        
// enciende led de modo activo
        switch(estado_actual) {
            case MODO_MANUAL: PORTD |= (1 << PD4); break;
            case MODO_EEPROM: PORTD |= (1 << PD5); break;
            case MODO_UART:   PORTD |= (1 << PD7); break;
        }
    }
}