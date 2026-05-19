/*
 * uart.c
 */ 

#define F_CPU 16000000UL
#include "uart.h"

void uart_init(uint32_t baudrate) {
// calcula el valor del registro ubrr para los baudios
    uint16_t ubrr_val = (F_CPU / (16 * baudrate)) - 1;
    
// configura registros de velocidad high y low
    UBRR0H = (uint8_t)(ubrr_val >> 8);
    UBRR0L = (uint8_t)(ubrr_val);
    
// habilita el receptor rx y transmisor tx
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    
// configura formato a 8 bits de datos y 1 bit de parada
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_transmit(uint8_t data) {
// espera a que el buffer este vacio
    while (!(UCSR0A & (1 << UDRE0)));
// coloca el dato en el registro para envio
    UDR0 = data;
}

uint8_t uart_receive_ready(void) {
// retorna verdadero si hay un dato sin leer en el buffer
    return (UCSR0A & (1 << RXC0));
}

uint8_t uart_read(void) {
// retorna el byte en el registro de datos seriales
    return UDR0;
}