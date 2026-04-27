#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define BAUD 9600
#define UBRR_VAL (F_CPU / 16 / BAUD - 1)  

void uart_init(void) {
    UBRR0H = (uint8_t)(UBRR_VAL >> 8);
    UBRR0L = (uint8_t)(UBRR_VAL);
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);   
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); 
}

void uart_send(uint8_t data) {
    while (!(UCSR0A & (1 << UDRE0)));  
    UDR0 = data;
}

uint8_t uart_recv(void) {
    while (!(UCSR0A & (1 << RXC0)));   
    return UDR0;
}


void adc_init(void) {
    ADMUX  = (1 << REFS0) | (1 << MUX1) | (1 << MUX2);
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t adc_read(void) {
    ADCSRA |= (1 << ADSC);             
    while (ADCSRA & (1 << ADSC));      
    return ADC;                        
}

void leds_set(uint8_t val) {

    PORTB = (PORTB & 0xC0) | (val & 0x3F);
    PORTD = (PORTD & 0x3F) | (val & 0xC0);
}

void send_str(const char *s) {
    while (*s) uart_send(*s++);
}

void show_menu(void) {
    send_str("\r\n1. Leer pot\r\n2. Enviar ascii\r\n> ");
}

int main(void) {
    uart_init();
    adc_init();
    DDRB |= 0x3F;        
    DDRD |= (1 << PD7) | (1 << PD6);

    show_menu();

    while (1) {
        uint8_t opcion = uart_recv();

        if (opcion == '1') {
            uint16_t adc_val = adc_read();
            uint8_t byte_val = (uint8_t)(adc_val >> 2);
            uart_send(byte_val);

            leds_set(byte_val);

            send_str(" (enviado)\r\n");

        } else if (opcion == '2') {
            send_str("Espera caracter: ");
            uint8_t c = uart_recv();
            leds_set(c);
            send_str("\r\nMostrado en LEDs: ");
            uart_send(c);
            send_str("\r\n");
        }

        show_menu();
    }
}
