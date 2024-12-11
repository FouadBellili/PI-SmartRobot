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
    if (front == 1 && right == 0 && left == 0) {
        // Si le capteur avant détecte la ligne, avancer tout droit
        MOTORS_moveForward(500); // Vous pouvez ajuster la vitesse selon vos besoins
    } else if (right == 1 && front == 0) {
        // Si le capteur droit détecte la ligne, tourner à droite
        MOTORS_turnLeft(500); // Vous pouvez ajuster la vitesse selon vos besoins
    } else if (left == 1 && front == 0) {
        // Si le capteur gauche détecte la ligne, tourner à gauche
        MOTORS_turnRight(500); // Vous pouvez ajuster la vitesse selon vos besoins
    } else if (right == 1 && front == 1) {
        // Si le capteur gauche détecte la ligne, tourner à gauche
        MOTORS_turnRight(500); // Vous pouvez ajuster la vitesse selon vos besoins
    } else if (left == 1 && front == 1) {
        // Si le capteur gauche détecte la ligne, tourner à gauche
        MOTORS_turnLeft(500); // Vous pouvez ajuster la vitesse selon vos besoins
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
