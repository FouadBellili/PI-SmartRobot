#ifndef MOVEMENT_H
#define MOVEMENT_H

/**
 * @file movement.h
 * @brief Interface pour gérer les mouvements du robot.
 *
 * Ce fichier fournit les prototypes des fonctions nécessaires pour contrôler
 * les mouvements du robot et sa logique de déplacement.
 */

/**
 * @brief Gère l'avance du robot.
 *
 * Cette fonction est responsable de faire avancer le robot tout en mettant à jour
 * les informations pertinentes sur l'écran LCD.
 *
 * @param lcdHandle Le handle (descripteur) de l'écran LCD utilisé pour afficher l'état.
 */
void MOVEMENT_handleForward(int lcdHandle);

/**
 * @brief Gère le mouvement vers la droite du robot.
 *
 * Cette fonction permet au robot de tourner à droite tout en mettant à jour
 * les informations pertinentes sur l'écran LCD.
 *
 * @param lcdHandle Le handle (descripteur) de l'écran LCD utilisé pour afficher l'état.
 */
void MOVEMENT_handleRight(int lcdHandle);

/**
 * @brief Gère le mouvement vers la gauche du robot.
 *
 * Cette fonction permet au robot de tourner à gauche tout en mettant à jour
 * les informations pertinentes sur l'écran LCD.
 *
 * @param lcdHandle Le handle (descripteur) de l'écran LCD utilisé pour afficher l'état.
 */
void MOVEMENT_handleLeft(int lcdHandle);

/**
 * @brief Gère la logique générale du déplacement du robot.
 *
 * Cette fonction coordonne les décisions de déplacement du robot en fonction
 * de son contrôleur et met à jour les informations pertinentes sur l'écran LCD.
 *
 * @param controller Un pointeur vers une instance de `RobotController` utilisée
 *                   pour prendre des décisions de mouvement.
 * @param lcdHandle Le handle (descripteur) de l'écran LCD utilisé pour afficher l'état.
 */
void MOVEMENT_robotLogic(RobotController* controller, int lcdHandle);

#endif // MOVEMENT_H
