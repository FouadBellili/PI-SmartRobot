#include <wiringPi.h>
#include <pcf8574.h>
#include <lcd.h>

#include <stdio.h>
#include <stdlib.h>
#include "lcd_control.h"

#define        AF_BASE    64
#define        AF_RS                (AF_BASE + 0)
#define        AF_RW                (AF_BASE + 1)
#define        AF_E                 (AF_BASE + 2)
#define        AF_LED               (AF_BASE + 3)

#define        AF_DB4               (AF_BASE + 4)
#define        AF_DB5               (AF_BASE + 5)
#define        AF_DB6               (AF_BASE + 6)
#define        AF_DB7               (AF_BASE + 7)

// Global lcd handle:
//static int lcdHandle;

typedef enum {AV, TG, TD, STOP} manoeuvre;

int init_lcd()
{
	int handle;
    int i;
    int count;
    
	wiringPiSetup();

    pcf8574Setup(AF_BASE,0x27); //pcf8574 I2C address
    
    handle = lcdInit (2, 16, 4, AF_RS, AF_E, AF_DB4,AF_DB5,AF_DB6,AF_DB7, 0,0,0,0) ;
    
    if (handle < 0)
    {
        fprintf (stderr, "lcdInit failed\n") ;
        exit (EXIT_FAILURE) ;
    }
    
    for(i=0;i<8;i++)
          pinMode(AF_BASE+i,OUTPUT);
    digitalWrite(AF_LED,1);
    digitalWrite(AF_RW,0);
    
    int x = 0;
    int y = 0;

    lcdClear(handle);
    lcdPosition(handle, x, y);
    return handle;
}

void write_on_lcd(int handle, int x, int y, manoeuvre action)
{
	lcdClear(handle);
	lcdPosition(handle, x, y);
	switch (action)
	{
		case AV: 
			lcdPuts(handle, "Avancer ^");
			lcdPosition(handle, 8,1);
			lcdPuts(handle, "|");
			break;
		case TD: 
			lcdPuts(handle, "Virage a droite ->");
			break;
		case TG: 
			lcdPuts(handle, "Virage a gauche <-");
			break;
		case STOP: 
			lcdPuts(handle, "Obstacle devant!");
			break;
		default: 
			lcdPuts(handle, "Action invalide");
			break;
	}
}

int main(void)
{   
	int handle;
	handle = init_lcd();
    write_on_lcd(handle, 0, 0, AV);
    
    return 0; 
}
