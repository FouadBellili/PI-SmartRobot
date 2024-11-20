#include "moteurs.h"
#include <wiringPi.h>
#include <stdio.h>

void initMotors() {
    wiringPiSetupGpio();
    pinMode(MOTEUR1_EN, PWM_OUTPUT);
    pinMode(MOTEUR1_IN1, OUTPUT);
    pinMode(MOTEUR1_IN2, OUTPUT);

    pinMode(MOTEUR2_EN, PWM_OUTPUT);
    pinMode(MOTEUR2_IN1, OUTPUT);
    pinMode(MOTEUR2_IN2, OUTPUT);
    
    digitalWrite(MOTEUR1_IN1, LOW); // initialisation a l'arret
    digitalWrite(MOTEUR1_IN2, LOW);
    digitalWrite(MOTEUR2_IN1, LOW);
    digitalWrite(MOTEUR2_IN2, LOW);

    pwmWrite(MOTEUR1_EN, 0);
    pwmWrite(MOTEUR2_EN, 0);
}

void avancer(int vitesse) {
    digitalWrite(MOTEUR1_IN1, HIGH);
    digitalWrite(MOTEUR1_IN2, LOW);
    pwmWrite(MOTEUR1_EN, vitesse); // vitesse entre 0 et 1024

    digitalWrite(MOTEUR2_IN1, HIGH);
    digitalWrite(MOTEUR2_IN2, LOW);
    pwmWrite(MOTEUR2_EN, vitesse);
}

void reculer(int vitesse) {
    digitalWrite(MOTEUR1_IN1, LOW);
    digitalWrite(MOTEUR1_IN2, HIGH);
    pwmWrite(MOTEUR1_EN, vitesse);

    digitalWrite(MOTEUR2_IN1, LOW);
    digitalWrite(MOTEUR2_IN2, HIGH);
    pwmWrite(MOTEUR2_EN, vitesse);
}

void arreter() {
    digitalWrite(MOTEUR1_IN1, LOW);
    digitalWrite(MOTEUR1_IN2, LOW);
    pwmWrite(MOTEUR1_EN, 0);

    digitalWrite(MOTEUR2_IN1, LOW);
    digitalWrite(MOTEUR2_IN2, LOW);
    pwmWrite(MOTEUR2_EN, 0);
}

void tournerGauche(int vitesse) {
  digitalWrite(MOTEUR1_IN1, LOW); // arrete le moteur droit 
    digitalWrite(MOTEUR1_IN2, LOW);
    pwmWrite(MOTEUR1_EN, 0);

    digitalWrite(MOTEUR2_IN1, HIGH);
    digitalWrite(MOTEUR2_IN2, LOW);
    pwmWrite(MOTEUR2_EN, vitesse);
}

void tournerDroite(int vitesse) {
    digitalWrite(MOTEUR1_IN1, HIGH);
    digitalWrite(MOTEUR1_IN2, LOW);
    pwmWrite(MOTEUR1_EN, vitesse);

    digitalWrite(MOTEUR2_IN1, LOW); // arrete le moteur gauche
    digitalWrite(MOTEUR2_IN2, LOW);
    pwmWrite(MOTEUR2_EN, 0);
}

int main() {
    initMoteurs();

    // Test de déplacement vers l'avant
    avancer(256); // 25% vitesse maximale
    delay(2000);  //  2 secondes

    avancer(512); // 50% de la vitesse maximale)
    delay(2000);  

    avancer(1023); // pleine vitesse
    delay(2000);   

    // Test de freinage
    arreter();
    delay(1000); // 

    // Test de recul
    reculer(512); // vitesse moyenne
    delay(2000);

    // Test tourner à gauche
    tournerGauche(512);
    delay(1000);

    // Test tourner à droite
    tournerDroite(512);
    delay(1000);

    // Arrêt final
    arreter();
    return 0;
}



