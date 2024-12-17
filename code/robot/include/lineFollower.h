/**
 * @file lineFollower.h
 * @brief Utilisation des suiveurs de ligne.
 *
 * Ce fichier contient les fonctions pour initialiser et utiliser les capteurs
 * suiveurs de ligne.
 *
 * @defgroup Suiveurs Capteurs suiveurs de ligne
 * @brief Fonctions pour utiliser les capteurs suiveurs de ligne.
 * @{
 */
#ifndef LINEFOLLOWER_H
#define LINEFOLLOWER_H

/**
 * @def FRONT_FOLLOWER
 * @brief Définit le pin du capteur avant de suivi de ligne.
 *
 * Cette macro représente le pin GPIO qui est utilisé pour le capteur avant de suivi de ligne.
 */
#define FRONT_FOLLOWER 25

/**
 * @def RIGHT_FOLLOWER
 * @brief Définit le pin du capteur droit de suivi de ligne.
 *
 * Cette macro représente le pin GPIO qui est utilisé pour le capteur droit de suivi de ligne.
 */
#define RIGHT_FOLLOWER 24

#define LEFT_FOLLOWER 23

/**
 * @brief Initialise les capteurs de suivi de ligne.
 *
 * Cette fonction configure les pins GPIO utilisés pour les capteurs de ligne (avant, gauche, droit) et les initialise
 * pour la lecture de l'état des capteurs. Elle est appelée au démarrage du programme pour configurer les périphériques nécessaires.
 */
void FOLLOWER_setup();

/**
 * @brief Lit les données des capteurs latéraux (gauche et droit).
 *
 * Cette fonction lit les valeurs des capteurs gauche et droit de suivi de ligne et effectue les traitements nécessaires
 * pour déterminer si les capteurs détectent une ligne ou non.
 */
int FOLLOWER_leftRead();
int FOLLOWER_rightRead();
/**
 * @brief Lit les données du capteur frontal.
 *
 * Cette fonction lit l'état du capteur avant de suivi de ligne et détermine si le robot est au-dessus de la ligne.
 */
int FOLLOWER_frontRead();


void FOLLOWER_read_sensors(int *front, int *right, int *left);
#endif
/** @} */
