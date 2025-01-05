#ifndef BUZZER_H
#define BUZZER_H

/**
 * @file buzzer.h
 * @brief Interface pour contrôler un buzzer.
 *
 * Ce fichier contient les définitions et les prototypes nécessaires pour
 * initialiser et contrôler un buzzer, y compris la lecture de tonalités
 * spécifiques et l'arrêt du son.
 */

// Définir le pin du buzzer (à adapter selon votre configuration)
#define BUZZER_PIN 16 /**< Pin GPIO utilisé pour le buzzer. */

/**
 * @brief Initialise le buzzer.
 *
 * Configure le pin du buzzer défini par BUZZER_PIN comme sortie. Cette fonction
 * doit être appelée avant d'utiliser les autres fonctions de ce module.
 */
void buzzerInit(void);

/**
 * @brief Joue une tonalité sur le buzzer.
 *
 * Cette fonction génère une tonalité à une fréquence spécifiée pendant une durée donnée.
 *
 * @param frequency La fréquence de la tonalité en hertz (Hz).
 * @param duration La durée de la tonalité en millisecondes (ms).
 *
 * @note Cette fonction est bloquante pendant la durée spécifiée.
 */
void playTone(int frequency, int duration);

/**
 * @brief Arrête le son du buzzer.
 *
 * Coupe tout signal actuellement envoyé au buzzer, le mettant en silence.
 */
void buzzerStop(void);

#endif // BUZZER_H
