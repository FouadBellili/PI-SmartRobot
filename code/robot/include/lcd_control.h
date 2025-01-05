#ifndef LCD_CONTROL_H
#define LCD_CONTROL_H

/**
 * @file lcd_control.h
 * @brief Interface pour contrôler un écran LCD via un module I2C.
 *
 * Ce fichier contient les définitions, les types et les prototypes nécessaires
 * pour initialiser et écrire sur un écran LCD connecté via un module I2C (PCF8574).
 */

#include <wiringPi.h>
#include <pcf8574.h>
#include <lcd.h>
#include <stdio.h>
#include <stdlib.h>

// Définition des pins pour l'écran LCD (basées sur l'adresse I2C 0x27)
/**
 * @brief Base utilisée pour les pins du module PCF8574.
 */
#define AF_BASE    64 /**< Base des pins pour le module I2C. */

/**
 * @brief Définitions des pins spécifiques pour le contrôle de l'écran LCD.
 */
#define AF_RS      (AF_BASE + 0) /**< Pin pour la ligne RS. */
#define AF_RW      (AF_BASE + 1) /**< Pin pour la ligne RW. */
#define AF_E       (AF_BASE + 2) /**< Pin pour la ligne Enable. */
#define AF_LED     (AF_BASE + 3) /**< Pin pour la LED de rétroéclairage. */
#define AF_DB4     (AF_BASE + 4) /**< Pin pour la ligne de données DB4. */
#define AF_DB5     (AF_BASE + 5) /**< Pin pour la ligne de données DB5. */
#define AF_DB6     (AF_BASE + 6) /**< Pin pour la ligne de données DB6. */
#define AF_DB7     (AF_BASE + 7) /**< Pin pour la ligne de données DB7. */

/**
 * @brief Type énuméré pour représenter les manœuvres.
 */
typedef enum {
    AV,   /**< Avancer. */
    TG,   /**< Tourner à gauche. */
    TD,   /**< Tourner à droite. */
    STOP  /**< Arrêt. */
} manoeuvre;

/**
 * @brief Initialise l'écran LCD.
 *
 * Configure le module PCF8574 et initialise les paramètres nécessaires pour
 * contrôler l'écran LCD via l'I2C. Cette fonction doit être appelée avant
 * d'utiliser l'écran.
 *
 * @return Un entier représentant le handle (descripteur) de l'écran LCD.
 *         Retourne un nombre négatif en cas d'échec.
 */
int init_lcd();

/**
 * @brief Écrit un message sur l'écran LCD.
 *
 * Permet d'afficher une action spécifique à une position donnée sur l'écran.
 *
 * @param handle Le handle (descripteur) de l'écran LCD obtenu avec `init_lcd`.
 * @param x La position X (colonne) sur l'écran LCD (commence à 0).
 * @param y La position Y (ligne) sur l'écran LCD (commence à 0).
 * @param action Une valeur du type `manoeuvre` représentant l'action à afficher.
 *
 * @note Les positions x et y doivent être dans les limites de l'écran.
 *       Par exemple, pour un écran 16x2 : x ∈ [0, 15] et y ∈ [0, 1].
 */
void write_on_lcd(int handle, int x, int y, manoeuvre action);

#endif // LCD_CONTROL_H
