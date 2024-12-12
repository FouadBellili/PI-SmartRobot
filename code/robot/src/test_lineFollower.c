#include "lineFollower.h"
#include "motors.h"
#include <wiringPi.h>
#include <stdio.h>
#include <stdlib.h>

// Fonction pour initialiser les pins des capteurs
void init_sensors() {
    // Initialisation des pins en mode entrée
    pinMode(FRONT_FOLLOWER, INPUT);
    pinMode(RIGHT_FOLLOWER, INPUT);
    pinMode(LEFT_FOLLOWER, INPUT);
}

// Fonction pour lire les valeurs des capteurs
void read_sensors(int *front, int *right, int *left) {
    *front = digitalRead(FRONT_FOLLOWER);
    *right = digitalRead(RIGHT_FOLLOWER);
    *left = digitalRead(LEFT_FOLLOWER);
}

// Fonction pour ajuster la direction du robot en fonction des valeurs des capteurs
void adjust_direction(int front, int right, int left) {
   if (front == 1 && right == 1 && left == 1) {
	delay(500);
	MOTORS_stopMotors();
	MOTORS_turnRight(500); 
	delay(500);
    }  else if (front == 1 && right == 0 && left == 0) {
        // Si seule la ligne droite est détectée, avancer
        MOTORS_moveForward(1024);
    } else if (right == 1 && front == 0) {
        // Si le capteur droit détecte la ligne, tourner légèrement à droite
        MOTORS_turnRight(500);
    } else if (left == 1 && front == 0) {
        // Si le capteur gauche détecte la ligne, tourner légèrement à gauche
        MOTORS_turnLeft(500);
    } else if (right == 1 && left == 1 && front == 0) {
        // Si les deux capteurs latéraux détectent la ligne, reculer ou ajuster
        MOTORS_moveBackward(300);
    } else if (front == 1 && (right == 1 || left == 1)) {
        // Si la ligne est en face et détectée sur les côtés, continuer à avancer
        MOTORS_moveForward(500);
    } else {
        // Si aucun capteur ne détecte la ligne, arrêter
        MOTORS_stopMotors();
    }
}

int main() {
    // Initialisation des capteurs et des moteurs
    int res = wiringPiSetupGpio();
    init_sensors();
    MOTORS_initMotors();

    // Boucle principale
    while (1) {
        int front, right, left;
        read_sensors(&front, &right, &left);
        adjust_direction(front, right, left);
        // Ajouter un délai si nécessaire
        delay(100);
  }

    return 0;
}
