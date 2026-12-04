#define F_CPU 8000000UL  
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <avr/sfr_defs.h>

#define USART_BAUDRATE 9600 
#define UBRR_VAL (((F_CPU / (USART_BAUDRATE * 16UL))) - 1)
#define SERVO_MIN 500     // Minimum pulse width in microseconds
#define SERVO_MAX 2500    // Maximum pulse width in microseconds


#define S0 PD4
#define S1 PD5
#define S2 PD6
#define S3 PD7
#define OUT PB0

uint16_t red_frequency = 0;
uint16_t green_frequency = 0;
uint16_t blue_frequency = 0;

uint16_t red_color = 0;
uint16_t green_color = 0;
uint16_t blue_color = 0;

// Function prototypes
void uart_init(uint8_t);
void send_bits(unsigned char);
void send_string(char*);
void gpio_init();
uint16_t read_color(uint8_t, uint8_t);
unsigned long pulseIn(uint8_t, uint8_t); 
unsigned long clockCyclesToMicroseconds(unsigned long);
long map(long, long, long, long, long );
void servo_init();
void servo_write(uint8_t, int);


int main(void) {
	uart_init(UBRR_VAL);
	gpio_init();
	servo_init();

	char buffer[128];

	while (1) {
		red_frequency = read_color(0, 0);
		green_frequency = read_color(1, 1);
		blue_frequency = read_color(0, 1);


        sprintf(buffer, "Raw: R=%d, G=%d, B=%d  ", red_frequency, green_frequency, blue_frequency);
        send_string(buffer);
	
        if (red_frequency < blue_frequency && red_frequency >= 20) {
            send_string(" - RED detected!\r\n");
			_delay_ms(200);
			servo_write(1, 60);
			_delay_ms(200);
			servo_write(2, 90);
			_delay_ms(200);
			servo_write(2, 120);
			_delay_ms(200);
			servo_write(2, 90);			
        } else if (red_frequency < blue_frequency && red_frequency < 20) {
            send_string(" - PINK detected!\r\n");
			_delay_ms(200);
			servo_write(1, 90);
			_delay_ms(200);
			servo_write(2, 90);
			_delay_ms(200);
			servo_write(2, 120);
			_delay_ms(200);
			servo_write(2, 90);				
        } else if (blue_frequency < red_frequency) {
            send_string(" - BLUE detected!\r\n");
			_delay_ms(200);
			servo_write(1, 120);
			_delay_ms(200);
			servo_write(2, 90);
			_delay_ms(200);
			servo_write(2, 120);
			_delay_ms(200);
			servo_write(2, 90);	
        } else {
            send_string(" - Unknown color\r\n");
			_delay_ms(200);
			servo_write(1, 0);
			servo_write(2, 90);
        }
	
		_delay_ms(2000);
	}
} 

void uart_init(uint8_t ubrr) {
	UBRR0H = (uint8_t)(ubrr >> 8);
	UBRR0L = (uint8_t)ubrr;
	UCSR0B = (1 << RXEN0) | (1 << TXEN0);
	UCSR0C = (3 << UCSZ00);
}

void send_bits(unsigned char data_bits) {
	while (!(UCSR0A & (1 << UDRE0))) {}
	UDR0 = data_bits;
}

void send_string(char* str) {
	while (*str != 0) {
		send_bits(*str++);
	}
}

void gpio_init() {
	DDRD |= (1 << S0) | (1 << S1) | (1 << S2) | (1 << S3);
	DDRB &= ~OUT;
	PORTB |= (1 << OUT);
	PORTD |= (1 << S0);
	PORTD &= ~(1 << S1);
}

uint16_t read_color(uint8_t s2, uint8_t s3) {
	// Set S2 and S3 pins
	if (s2) {
		PORTD |= (1 << S2);  // Set S2 high
		} else {
		PORTD &= ~(1 << S2); // Set S2 low
	}

	if (s3) {
		PORTD |= (1 << S3);  // Set S3 high
		} else {
		PORTD &= ~(1 << S3); // Set S3 low
	}

	// Read the pulse width
	return pulseIn(OUT, 0);
}

unsigned long clockCyclesToMicroseconds(unsigned long cycles) {
	return cycles / (F_CPU / 1000000L);
}

unsigned long pulseIn(uint8_t pin, uint8_t state) {
	uint8_t bit = _BV(pin);
	unsigned long width = 0;
	unsigned long numloops = 0;
	const unsigned long maxloops = F_CPU / (16 * 1000000 / 1000000L);

	while ((PINB & bit) == (state ? bit : 0))
	if (numloops++ == maxloops)
	return 0;

	while ((PINB & bit) != (state ? bit : 0))
	if (numloops++ == maxloops)
	return 0;

	while ((PINB & bit) == (state ? bit : 0)) {
		if (numloops++ == maxloops)
		return 0;
		width++;
	}

	return clockCyclesToMicroseconds(width * 21 + 16);
}

long map(long x, long in_min, long in_max, long out_min, long out_max) {
	return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void servo_init() {
	// Set PB1 and PB2 as outputs for Servos
	DDRB |= (1 << 1) | (1 << 2);

	// Timer1 setup for both servos
	TCCR1A |= (1 << COM1A1) | (1 << COM1B1) | (1 << WGM11); // Non-inverted PWM on PB1 and PB2
	TCCR1B |= (1 << WGM13) | (1 << WGM12) | (1 << CS11); // Prescaler = 8, TOP in ICR1

	// Set ICR1 for 20ms period (50Hz) with prescaler 8
	ICR1 = (F_CPU / 8) / 50 - 1;
}

void servo_write(uint8_t servo, int angle) {
	long pulseWidth = map(angle, 0, 180, SERVO_MIN, SERVO_MAX);
	switch (servo) {
		case 1: // Servo 1 on PB1 (OC1A)
		OCR1A = (F_CPU / 8) * pulseWidth / 1000000 - 1;
		break;
		case 2: // Servo 2 on PB2 (OC1B)
		OCR1B = (F_CPU / 8) * pulseWidth / 1000000 - 1;
		break;
	}
}
