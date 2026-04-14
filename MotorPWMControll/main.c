/*
 * MotorPWMControll.c
 *
 * Created: 13/4/2026 09:42:45
 * Author : jhare
 */ 

#include <avr/io.h>
#include "PinControl/PinControl.h"

uint8_t directionFlag = 0;
uint8_t 25_Flag = 0;
uint8_t 50_Flag = 0;
uint8_t 75_Flag = 0;
uint8_t 100_Flag = 0;


int main(void)
{
	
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

	//Timer0 Config. (PWM no inversor)
	TCCR0A |= (1<<COM0A1)|(0<<COM0A0);
	TCCR0A |= (1<<COM0B1)|(0<<COM0B0);
	// Fast PWM
	TCCR0A |= (1<<WGM01)|(1<<WGM00);
	//Top = 0xFF
	TCCR0B |= (0<<WGM02);
	//ClockSelect=101; Prescaler 1024
	TCCR0B |= (1<<CS02)|(0<<CS01)|(1<<CS00);
		
    while (1) 
    {
    }
}


void leerDireccion()
{
	directionFlag = readPinStatus('B',0);
}

void leerPotencia()
{
	25_Flag = readPinStatus('B',1);
	50_Flag = readPinStatus('B',2);
	75_Flag = readPinStatus('B',3);
	100_Flag = readPinStatus('B',4);
}

void determinarMovimiento()
{
	// Si hay mas de uno activo, el mas alto sera el que se ejecutara
	if(directionFlag = 0)
	{
		OCR0A = 0;
		OCR0A = 63*25_Flag;
		OCR0A = 127*50_Flag;
		OCR0A = 191*75_Flag;
		OCR0A = 255*100_Flag;
		
	}
	else {
		OCR0B = 0;
		OCR0B = 63*25_Flag;
		OCR0B = 127*50_Flag;
		OCR0B = 191*75_Flag;
		OCR0B = 255*100_Flag;
	}
}

