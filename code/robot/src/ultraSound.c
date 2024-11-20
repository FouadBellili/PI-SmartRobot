#include <wiringPi.h>
#include <stdio.h>
#include <sys/time.h>
#include "ultraSound.h"


void ULTRASOUND_init(void) {
  pinMode(ULTRA_ECHO, INPUT);
  pinMode(ULTRA_TRIG, OUTPUT); }

float ULTRASOUND_disMeasure(void) {
  struct timeval tv1, tv2;
  long start, stop;
  float dis;
  digitalWrite(ULTRA_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRA_TRIG, HIGH);
  // Produire une impulsion
  delayMicroseconds(10);
  digitalWrite(ULTRA_TRIG, LOW);
  while (!(digitalRead(ULTRA_ECHO)));
  // Attendre le signal haut
  gettimeofday(&tv1, NULL);
  // Temps de départ
  while (digitalRead(ULTRA_ECHO));
  // Attendre le signal bas
  gettimeofday(&tv2, NULL);
  // Temps de fin
  start = tv1.tv_sec * 1000000 + tv1.tv_usec;
  stop = tv2.tv_sec * 1000000 + tv2.tv_usec;
  dis = (float)(stop - start) / 1000000 * 34000 / 2;
  // Calcul de la distance
  return dis;
}

int main() {
  wiringPiSetupGpio();
  // Initialiser la bibliothèque WiringPi
  ULTRASOUND_init();
  while (1) {
    float res = ULTRASOUND_disMeasure();
    printf("Distance: %.2f cm\n", res);
    // Afficher la distance en centimètres
    delay(500);
    // Petite pause pour éviter une boucle trop rapide
  } return 0;
}
