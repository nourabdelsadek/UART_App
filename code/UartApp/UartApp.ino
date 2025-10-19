#include <avr/io.h>
#include "Uart.h"
#define LED_PIN 0
#define BUTTON_PIN 1

bool my_strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2))
      s1++, s2++;

    return (*s1 == '\0' && *s2 == '\0');
}

int main(void){
    Uart_Init();
    DDRB = (DDRB | (1 << LED_PIN)) & ~(1 << BUTTON_PIN);
    PORTB |= (1 << BUTTON_PIN);
    int button_last_state = 0;
    char buffer[16];
    int idx = 0;
    while(1){
        if(UCSR0A & (1 << RXC0)){
            idx = 0;
            while(1){
                char ch = Uart_ReadData();
                if(ch == '\r' || ch == '\n')
                    break;
                if(idx < sizeof(buffer) - 1)
                    buffer[idx] = ch, idx += 1;
            }
            buffer[idx] = '\0';
            if(my_strcmp(buffer, "led_on")){
                PORTB |= (1 << LED_PIN);
                Uart_SendString("LED is ON\n", 10);
            }
            else if(my_strcmp(buffer, "led_off")){
                PORTB &= ~(1 << LED_PIN);
                Uart_SendString("LED is OFF\n", 11);
            }
        }

        int button_current_state = (PINB >> BUTTON_PIN) & 1;
        if(button_current_state != button_last_state){
            button_last_state = button_current_state;

            if(button_current_state)
              Uart_SendString("button_pressed\n", 15);
            else
              Uart_SendString("button_released\n", 16);
        }
    }
    return 0;
}