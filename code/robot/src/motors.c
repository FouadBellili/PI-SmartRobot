#include "motors.h"
#include <wiringPi.h>
#include <stdio.h>

/**
 * @brief Initialise les moteurs en configurant les broches comme sorties et en réglant l'état initial à l'arrêt.
 */
void MOTORS_initMotors() {
    wiringPiSetupGpio();
    pinMode(MOTOR1_EN, PWM_OUTPUT);
    pinMode(MOTOR1_IN1, OUTPUT);
    pinMode(MOTOR1_IN2, OUTPUT);

    pinMode(MOTOR2_EN, PWM_OUTPUT);
    pinMode(MOTOR2_IN1, OUTPUT);
    pinMode(MOTOR2_IN2, OUTPUT);

    digitalWrite(MOTOR1_IN1, LOW); // Initialisation à l'arrêt
    digitalWrite(MOTOR1_IN2, LOW);
    digitalWrite(MOTOR2_IN1, LOW);
    digitalWrite(MOTOR2_IN2, LOW);

    pwmWrite(MOTOR1_EN, 0);
    pwmWrite(MOTOR2_EN, 0);
}

/**
 * @brief Fait avancer les deux moteurs à une vitesse donnée.
 *
 * @param speed Vitesse des moteurs (valeur entre 0 et 1024).
 */
void MOTORS_moveForward(int speed) {
    digitalWrite(MOTOR1_IN1, LOW);
    digitalWrite(MOTOR1_IN2, HIGH);
    pwmWrite(MOTOR1_EN, speed); // Vitesse entre 0 et 1024

    digitalWrite(MOTOR2_IN1, HIGH);
    digitalWrite(MOTOR2_IN2, LOW);
    pwmWrite(MOTOR2_EN, speed);
}

/**
 * @brief Fait reculer les deux moteurs à une vitesse donnée.
 *
 * @param speed Vitesse des moteurs (valeur entre 0 et 1024).
 */
void MOTORS_moveBackward(int speed) {
    digitalWrite(MOTOR1_IN1, LOW);
    digitalWrite(MOTOR1_IN2, HIGH);
    pwmWrite(MOTOR1_EN, speed);

    digitalWrite(MOTOR2_IN1, LOW);
    digitalWrite(MOTOR2_IN2, HIGH);
    pwmWrite(MOTOR2_EN, speed);
}

/**
 * @brief Arrête immédiatement les deux moteurs.
 */
void MOTORS_stopMotors() {
    digitalWrite(MOTOR1_IN1, LOW);
    digitalWrite(MOTOR1_IN2, LOW);
    pwmWrite(MOTOR1_EN, 0);

    digitalWrite(MOTOR2_IN1, LOW);
    digitalWrite(MOTOR2_IN2, LOW);
    pwmWrite(MOTOR2_EN, 0);
}

/**
 * @brief Effectue un virage vers la gauche en arrêtant le moteur droit et en faisant avancer le moteur gauche.
 *
 * @param speed Vitesse à laquelle effectuer le virage (valeur entre 0 et 1024).
 */
void MOTORS_turnLeft(int speed) {
    digitalWrite(MOTOR1_IN1, LOW); // Arrête le moteur droit
    digitalWrite(MOTOR1_IN2, LOW);
    pwmWrite(MOTOR1_EN, 0);

    digitalWrite(MOTOR2_IN1, HIGH);
    digitalWrite(MOTOR2_IN2, LOW);
    pwmWrite(MOTOR2_EN, speed);
}

/**
 * @brief Effectue un virage vers la droite en arrêtant le moteur gauche et en faisant avancer le moteur droit.
 *
 * @param speed Vitesse à laquelle effectuer le virage (valeur entre 0 et 1024).
 */
void MOTORS_turnRight(int speed) {
    digitalWrite(MOTOR1_IN1, LOW);
    digitalWrite(MOTOR1_IN2, HIGH);
    pwmWrite(MOTOR1_EN, speed);

    digitalWrite(MOTOR2_IN1, LOW); // Arrête le moteur gauche
    digitalWrite(MOTOR2_IN2, LOW);
    pwmWrite(MOTOR2_EN, 0);
}

// Définir une variable globale pour stocker la dernière instruction
int last_instruction = 0;

// Fonction pour ajuster la direction des moteurs
void MOTORS_adjust_direction(int front, int right, int left) {
    if (front == 1 && right == 1 && left == 1) {
        delay(500);
        MOTORS_stopMotors();
        MOTORS_turnRight(400);
        delay(500);
        last_instruction = 1; // Tourner à droite
    } else if (front == 1 && right == 0 && left == 0) {
        // Si seule la ligne droite est détectée, avancer
        MOTORS_moveForward(400);
        last_instruction = 2; // Avancer
    } else if (right == 1 && front == 0) {
        // Si le capteur droit détecte la ligne, tourner légèrement à droite
        MOTORS_turnRight(400);
        last_instruction = 3; // Tourner légèrement à droite
    } else if (left == 1 && front == 0) {
        // Si le capteur gauche détecte la ligne, tourner légèrement à gauche
        MOTORS_turnLeft(400);
        last_instruction = 4; // Tourner légèrement à gauche
    } else if (right == 1 && left == 1 && front == 0) {
        // Si les deux capteurs latéraux détectent la ligne, reculer ou ajuster
        MOTORS_moveBackward(400);
        last_instruction = 5; // Reculer
    } else {
        // Si aucun capteur ne détecte la ligne, arrêter
        MOTORS_return_to_last_instruction();
    }
}

// Fonction pour revenir à la dernière instruction
void MOTORS_return_to_last_instruction() {
    switch (last_instruction) {
        case 1:
            MOTORS_turnLeft(400); // Annuler le tourner à droite
            break;
        case 2:
            MOTORS_moveBackward(400); // Annuler l'avancer
            break;
        case 3:
            MOTORS_turnLeft(400); // Annuler le tourner légèrement à droite
            break;
        case 4:
            MOTORS_turnRight(400); // Annuler le tourner légèrement à gauche
            break;
        case 5:
            MOTORS_moveForward(400); // Annuler le reculer
            break;
        default:
            // Aucune instruction précédente
            break;
    }
}
