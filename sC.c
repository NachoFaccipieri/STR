#include <htc.h>
#define _XTAL_FREQ 1000000

int volatile flagTimer = 0;

int main(void){
	//TRISB &= !((RB4<<1) | (RB5<<1));
	TRISB = 0b11001111;
	//TRISA &= !((RA0<<1) | (RA1<<1));
	TRISA = 0b00011;

	//Config timer
	TMR0=12;
	OPTION_REG= 0b00000111;
	GIE=1;
	T0IE=1;
	

	//Encendido de LEDs
	RB4 = 1;
	RB5 = 1;


	while(1){
		if(RA0 == 0 || RA1 == 0){
			RB4 = !RB4;
			while(1){
				if(flagTimer){ 
				  RB5 = !RB5;
				  RB4 = !RB4;
				  flagTimer = 0;
				}
			}
		}
	}
}

void interrupt ISR(void) {
	//Interrupción timer0
	if (T0IF) {
		// Limpiar flag
		T0IF = 0;
		flagTimer = 1;
    }

}