/*
 * MotorPWMControll.c
 *
 * Created: 13/4/2026 09:42:45
 * Author : jhare
 */ 

#define F_CPU 16000000L
#include <avr/io.h>
#include "PinControl/PinControl.h"

void leerDireccion();
void leerPotencia();
void determinarMovimiento();

uint8_t directionFlag = 0;
uint8_t flag25 = 0;
uint8_t flag50 = 0;
uint8_t flag75 = 0;
uint8_t flag100 = 0;

int main(void){
	// Pines PWM
	pinMode('D', 5, OUTPUT);
	pinMode('D', 6, OUTPUT);
	
	// Entradas Pull Up
	pinMode('B', 0, INPUT);
	pinMode('B', 1, INPUT);
	pinMode('B', 2, INPUT);
	pinMode('B', 3, INPUT);
	pinMode('B', 4, INPUT);
	PORTB |= (1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB3) | (1 << PB4);
	//B0 es direccion; el resto son velocidad

	//Timer0 Config. (PWM no inversor)
	TCCR0A |= (1<<COM0A1)|(0<<COM0A0);
	TCCR0A |= (1<<COM0B1)|(0<<COM0B0);
	// Fast PWM
	TCCR0A |= (1<<WGM01)|(1<<WGM00);
	//Top = 0xFF
	TCCR0B |= (0<<WGM02);
	//ClockSelect=101; Prescaler 1024
	TCCR0B |= (1<<CS02)|(0<<CS01)|(1<<CS00);
		
    while(1){
		leerDireccion();
		leerPotencia();
		determinarMovimiento();
    }
}


void leerDireccion(){
	directionFlag = readPinStatus('B',0);
}

void leerPotencia(){
	flag25 = readPinStatus('B',1);
	flag50 = readPinStatus('B',2);
	flag75 = readPinStatus('B',3);
	flag100 = readPinStatus('B',4);
}

void determinarMovimiento(){
	// Intercambiar entre 0's (Presionado) y 1's (No presionado)
	if(directionFlag == 1){
		OCR0B = 0;
		
		if(flag25 == 0){
			OCR0A = 63;
		}else if(flag50 == 0){
			OCR0A = 127;
		}else if(flag75 == 0){
			OCR0A = 191;
		}else if(flag100 == 0){
			OCR0A = 255;
		}else{
			OCR0A = 0;
		}
		
	}else{
		OCR0A = 0;
		
		if(flag25 == 0){
			OCR0B = 63;
		}else if(flag50 == 0){
			OCR0B = 127;
		}else if(flag75 == 0){
			OCR0B = 191;
		}else if(flag100 == 0){
			OCR0B = 255;
		}else{
			OCR0B = 0;
		}
	}
}