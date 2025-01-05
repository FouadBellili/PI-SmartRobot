#ifndef MOTORS_H
#define MOTORS_H

/**
 * @file motors.h
 * @brief Interface pour contrôler les moteurs du robot.
 *
 * Ce fichier contient les définitions des broches et les prototypes des fonctions
 * nécessaires pour contrôler les moteurs du robot, y compris la gestion des déplacements
 * dans différentes directions et la gestion des vitesses.
 */

// Définitions des broches pour le moteur 1
#define MOTOR1_EN 12    ///< Broche d'activation pour le moteur 1
#define MOTOR1_IN1 17   ///< Broche d'entrée 1 pour le moteur 1
#define MOTOR1_IN2 18    ///< Broche d'entrée 2 pour le moteur 1

// Définitions des broches pour le moteur 2
#define MOTOR2_EN 13    ///< Broche d'activation pour le moteur 2
#define MOTOR2_IN1 22   ///< Broche d'entrée 1 pour le moteur 2
#define MOTOR2_IN2 27   ///< Broche d'entrée 2 pour le moteur 2

/**
 * @brief Initialise les moteurs en configurant les broches nécessaires comme sorties.
 */
void MOTORS_initMotors();

/**
 * @brief Fait avancer les deux moteurs à une vitesse donnée.
 *
 * @param speed La vitesse des moteurs (plage selon l'implémentation, typiquement 0-255 pour le PWM).
 */
void MOTORS_moveForward(int speed);

/**
 * @brief Fait reculer les deux moteurs à une vitesse donnée.
 *
 * @param speed La vitesse des moteurs (plage selon l'implémentation, typiquement 0-255 pour le PWM).
 */
void MOTORS_moveBackward(int speed);

/**
 * @brief Arrête immédiatement les deux moteurs.
 */
void MOTORS_stopMotors();

/**
 * @brief Effectue une rotation vers la gauche en contrôlant la vitesse ou la direction des moteurs.
 *
 * @param speed La vitesse à laquelle effectuer le virage (plage selon l'implémentation).
 */
void MOTORS_turnLeft(int speed);

/**
 * @brief Effectue une rotation vers la droite en contrôlant la vitesse ou la direction des moteurs.
 *
 * @param speed La vitesse à laquelle effectuer le virage (plage selon l'implémentation).
 */
void MOTORS_turnRight(int speed);

void MOTORS_adjust_direction(int front, int right, int left);

void MOTORS_return_to_last_instruction();

#endif // MOTORS_H
