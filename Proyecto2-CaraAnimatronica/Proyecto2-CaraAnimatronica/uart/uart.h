/*
 * uart.h
 * descripcion: configuracion y manejo de la comunicacion serial uart
 */ 

#ifndef UART_H_
#define UART_H_

#include <avr/io.h>
#include <stdint.h>

// inicializa la uart a los baudios requeridos
void uart_init(uint32_t baudrate);

// envia un caracter por el puerto serial
void uart_transmit(uint8_t data);

// recibe un caracter de forma no bloqueante
uint8_t uart_receive_ready(void);

// lee el byte recibido del registro
uint8_t uart_read(void);

#endif /* UART_H_ */