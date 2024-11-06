#include <stdio.h>
#include <wiringPi.h>

#define A 22
#define D 27

int main(void){
	wiringPiSetup();
	pinMode(A, INPUT);
	pinMode(D, INPUT);
	while(1){
		int etat = digitalRead(D);
		
		printf("Valeur du capteur: %d\n", etat);
		
		delay(500);
	}
	
	return 0;
}
		
