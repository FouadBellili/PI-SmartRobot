#ifndef LCD_CONTROL_H
#define LCD_CONTROL_H

#include <wiringPi.h>
#include <pcf8574.h>
#include <lcd.h>
#include <stdio.h>
#include <stdlib.h>

// Définition des pins pour l'écran LCD (basées sur l'adresse I2C 0x27)
#define AF_BASE    64
#define AF_RS      (AF_BASE + 0)
#define AF_RW      (AF_BASE + 1)
#define AF_E       (AF_BASE + 2)
#define AF_LED     (AF_BASE + 3)

#define AF_DB4     (AF_BASE + 4)
#define AF_DB5     (AF_BASE + 5)
#define AF_DB6     (AF_BASE + 6)
#define AF_DB7     (AF_BASE + 7)

// Définition du type pour les manœuvres
typedef enum {AV, TG, TD, STOP} manoeuvre;

// Prototype des fonctions
int init_lcd();
void write_on_lcd(int handle, int x, int y, manoeuvre action);

#endif // LCD_CONTROL_H
