#include <htc.h>
#define _XTAL_FREQ 1000000

unsigned int leerADC();
void actDis(unsigned int);

int main(void){
	TRISA = 0b000001;
	TRISB = 0b00000000;
	//Control de latchs
	TRISD = 0b00000000;

	PORTB = 0;
	PORTD = 0;

	ADCON0 = 0b00000001;
	ADCON1 = 0b10001110;

	unsigned int valorADC;
	while(1){
		valorADC = leerADC();
		actDis(valorADC);
		__delay_ms(500);
	}
}

unsigned int leerADC() {
	//delay para esperar la lectura
	__delay_ms(1);

	//se inicia la conversión del ADC
	GO_nDONE = 1;
	//Se espera a la finalización de la conversión
	while(GO_nDONE);
	//devolución de valor
	return (ADRESH<<8) | ADRESL;
}

void actDis (unsigned int valorADC){
	unsigned int valorDig;

	//Se almacenan los dígitos más significativos
	valorDig = (valorADC) & 0xFF;
	//Se muestran los bits
	PORTB = valorDig;

	//Activa el primer latch
	RD6 =1;
	//Desactiva el latch
	RD6 =0;

	//Estabilidad
	__delay_ms(1);

	valorDig = (valorADC>>8) & 0xFF;
	PORTB=valorDig;

	//Misma lógica para el segundo Latch
	RD7=1;
	RD7=0;

	__delay_ms(1);
}
