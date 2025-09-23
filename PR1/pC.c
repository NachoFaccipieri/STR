#include <htc.h>
#define _XTAL_FREQ 4000000

int main(void){
	//TRISB &= !((RB4<<1) | (RB5<<1));
	TRISB = 0b11001111;
	//TRISA &= !((RA0<<1) | (RA1<<1));
	TRISA = 0b00011;
	RB4 = 1;
	RB5 = 1;
	while(1){
		if(RA0 == 0 || RA1 == 0){
			while(1){
				RB4 = !RB4;
				__delay_ms(250);
				RB4 = !RB4;
				RB5 = !RB5;
				__delay_ms(250);
				RB5 = !RB5;

			}
		}
	}
}