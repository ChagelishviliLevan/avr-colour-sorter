#define F_CPU 8000000UL  // Change to 8 MHz
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <avr/sfr_defs.h>

#define USART_BAUDRATE 9600  // Change baud rate to 9600
#define UBRR_VAL (((F_CPU / (USART_BAUDRATE * 16UL))) - 1)
#define SERVO_MIN 500     // Minimum pulse width in microseconds
#define SERVO_MAX 2500    // Maximum pulse width in microseconds
//#ifndef _BV
//#define _BV(bit) (1 << (bit))
//#endif




long map(long, long, long, long, long );
void servo_init();
void servo_write(uint8_t, int);


int main(void) {

	servo_init();


	while (1) {

		servo_write(2, 180);
		_delay_ms(2000);

		servo_write(2, 90);
		_delay_ms(2000);

	}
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
