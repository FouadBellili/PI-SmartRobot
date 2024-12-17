/**
 * @file ultraSound.h
 * @brief Utilisation du capteur à ultrasons.
 *
 * Ce fichier contient les fonctions pour initialiser et utiliser le capteur
 * à ultrasons afin de mesurer des distances.
 *
 * @defgroup Ultrasons Capteur à Ultrasons
 * @brief Fonctions pour mesurer des distances avec le capteur.
 * @{
 */
#ifndef ULTRASOUND_H
#define ULTRASOUND_H


/**
 * @def ULTRA_TRIG
 * @brief Broche de déclenchement du capteur à ultrasons.
 *
 * Cette broche est utilisée pour envoyer le signal de déclenchement au capteur.
 */
#define ULTRA_TRIG 5

/**
 * @def ULTRA_ECHO
 * @brief Broche d'écho du capteur à ultrasons.
 *
 * Cette broche est utilisée pour recevoir le signal de retour du capteur,
 * permettant de mesurer la distance.
 */
#define ULTRA_ECHO 6

/**
 * @brief Initialise le capteur à ultrasons.
 *
 * Configure les broches TRIG et ECHO nécessaires pour le fonctionnement
 * du capteur à ultrasons.
 */
void ULTRASOUND_init();

/**
 * @brief Mesure la distance avec le capteur à ultrasons.
 *
 * Cette fonction déclenche le capteur à ultrasons et calcule la distance
 * en fonction du temps pris par le signal pour revenir.
 *
 * @return La distance mesurée en centimètres (type `float`).
 */
float ULTRASOUND_disMeasure(void);

int ULTRASOUND_checkThreshold();

#endif
/** @} */
