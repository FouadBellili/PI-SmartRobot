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
    pwmWrite(MOTOR1_EN, (int)((speed * 9) / 10)); // Vitesse entre 0 et 1024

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
    digitalWrite(MOTOR1_IN1, HIGH);
    digitalWrite(MOTOR1_IN2, LOW);
    pwmWrite(MOTOR1_EN, (int)((speed * 9) / 10));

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
    digitalWrite(MOTOR1_IN1, HIGH); // Arrête le moteur droit
    digitalWrite(MOTOR1_IN2, LOW);
    pwmWrite(MOTOR1_EN, (int)((speed) / 10));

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
    pwmWrite(MOTOR1_EN, (int)((speed * 9) / 10));

    digitalWrite(MOTOR2_IN1, LOW); // Arrête le moteur gauche
    digitalWrite(MOTOR2_IN2, HIGH);
    pwmWrite(MOTOR2_EN, (int)((speed) / 10));
}

void MOTORS_adjust_direction(int front, int right, int left) {
    if (front == 1 && (right == 1 || left == 1)) {
        if (frontState == 1 && (leftState == 1 || rightState == 1)) {
            printf("Intersection détectée!\n");
            MOTORS_moveForward(400);
            delay(1250);
            printf("Stop!\n");
            MOTORS_stopMotors();
            delay(400);
            break;}
    }
   else if (front == 1 && right == 0 && left == 0) {
        // Si seule la ligne droite est détectée, avancer
        MOTORS_moveForward(500);
    } else if (right == 1 && front == 0) {
        // Si le capteur droit détecte la ligne, tourner légèrement à droite
        MOTORS_turnRight(400);
    } else if (left == 1 && front == 0) {
        // Si le capteur gauche détecte la ligne, tourner légèrement à gauche
        MOTORS_turnLeft(400);
    } else {
        // Si aucun capteur ne détecte la ligne, arrêter
        MOTORS_moveForward(600);
    }
}
