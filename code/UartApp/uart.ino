#ifndef __AVR_ATmega328P__
#include <avr/iom328p.h>
#endif
#include "Uart.h"

void Uart_SetBaudRate(unsigned short BuadRate){
    unsigned short UBBR = ( (F_CPU / 16) /  BuadRate ) - 1;
    UBRR0L = (UBBR & 0xFF);
    UBRR0H = (( UBBR >> 8 ) & 0xFF);
}

void Uart_Init(void){
    Uart_SetBaudRate(9600);
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void Uart_SendChar(unsigned char DataByte){
    while (!(UCSR0A & ( 1 << UDRE0)));
    UDR0 = DataByte;
}

unsigned char Uart_ReadData(void){
    while (!(UCSR0A & ( 1 << RXC0)));
    return UDR0;
}

void Uart_SendString(char DataString[], unsigned char Size){
    for (int i = 0; DataString[i]; ++i)
        Uart_SendChar(DataString[i]);
}