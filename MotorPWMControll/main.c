/*
 * MotorPWMControll.c
 *
 * Created: 13/4/2026 09:42:45
 * Author : jhare
 */ 

#define F_CPU 16000000L
#include <avr/io.h>
#include <avr/interrupt.h>
#include "PinControl/PinControl.h"

void determinarMovimiento();

uint8_t directionFlag = 0;
uint8_t flagValue = 0;

int main(void){
	//DDRD Config.
	DDRD |= 1<<PIND5; //D5 como salida
	DDRD |= 1<<PIND6; //D6 como salida
	
	// PORTB as Controller;
	DDRB &= ~(1<<PINB0); // B0 como entrada
	DDRB &= ~(1<<PINB1); // B1 como entrada
	DDRB &= ~(1<<PINB2); // B2 como entrada
	DDRB &= ~(1<<PINB3); // B3 como entrada
	DDRB &= ~(1<<PINB4); // B4 como entrada
	//B0 es direccion; el resto son velocidad
	
	// Habilitar interrupciones
	PORTB |= (1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB3) | (1 << PB4);
	PCICR |= (1 << PCIE0);
	PCMSK0 |= (1 << PCINT0) | (1 << PCINT1) | (1 << PCINT2) | (1 << PCINT3) | (1 << PCINT4);
	sei();

	//Timer0 Config. (PWM no inversor)
	TCCR0A |= (1<<COM0A1)|(0<<COM0A0);
	TCCR0A |= (1<<COM0B1)|(0<<COM0B0);
	// Fast PWM
	TCCR0A |= (1<<WGM01)|(1<<WGM00);
	//Top = 0xFF
	TCCR0B |= (0<<WGM02);
	//ClockSelect=101; Prescaler 1024
	TCCR0B |= (1<<CS02)|(0<<CS01)|(1<<CS00);
		
    while (1){
		determinarMovimiento();
	}
}


// Iterrupciones en el puerto B
ISR(PCINT0_vect){
	uint8_t status = PINB;

	// Verificar estado de cada pin
	if (!(status & (1 << PB0))){
		if(directionFlag == 0){
			directionFlag = 1;
		}else{
			directionFlag = 0;
		}
	}

	if (!(status & (1 << PB1))){
		flagValue = 63;
	}

	if (!(status & (1 << PB2))){
		flagValue = 127;
	}

	if (!(status & (1 << PB3))){
		flagValue = 191;
	}

	if (!(status & (1 << PB4))){
		flagValue = 255;
	}
}

void determinarMovimiento(){
	// Determinar direccion de movimiento
	if(directionFlag == 0){
		OCR0B = 0;
		OCR0A = flagValue;
	}else{
		OCR0A = 0;
		OCR0B = flagValue;
	}
}