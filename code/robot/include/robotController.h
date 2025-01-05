#ifndef ROBOT_CONTROLLER_H
#define ROBOT_CONTROLLER_H

/**
 * @file robot_controller.h
 * @brief Interface pour gérer les commandes du robot.
 *
 * Ce fichier fournit les définitions et les prototypes nécessaires pour initialiser,
 * charger, lire et détruire les commandes utilisées par le contrôleur du robot.
 */

#include <stddef.h>

/**
 * @brief Énumération des types de commandes disponibles pour le robot.
 */
typedef enum {
    FORWARD, /**< Commande pour avancer. */
    LEFT,    /**< Commande pour tourner à gauche. */
    RIGHT,   /**< Commande pour tourner à droite. */
    INVALID  /**< Commande invalide ou non reconnue. */
} Command;

/**
 * @brief Structure représentant le contrôleur du robot.
 *
 * Cette structure contient une liste de commandes et leur nombre, permettant
 * de gérer les actions du robot.
 */
typedef struct {
    Command* commands;  /**< Tableau des commandes à exécuter. */
    size_t numCommands; /**< Nombre de commandes dans le tableau. */
} RobotController;

/**
 * @brief Initialise un contrôleur de robot.
 *
 * Alloue et configure les ressources nécessaires pour gérer un contrôleur de robot.
 * Après initialisation, le contrôleur sera prêt à recevoir des commandes.
 *
 * @param controller Un pointeur vers une instance de `RobotController` à initialiser.
 */
void CONTROLLER_initRobotController(RobotController* controller);

/**
 * @brief Charge les commandes dans le contrôleur du robot.
 *
 * Remplit le tableau des commandes dans la structure `RobotController` avec des données.
 * Cette fonction peut lire les commandes depuis une entrée utilisateur.
 *
 * @param controller Un pointeur vers une instance de `RobotController` où les
 *                   commandes seront chargées.
 * @return Un entier indiquant le succès de l'opération :
 *         - 0 si les commandes ont été chargées avec succès.
 *         - Une valeur négative si une erreur s'est produite.
 */
int CONTROLLER_chargerCommandes(RobotController* controller);

/**
 * @brief Détruit un contrôleur de robot.
 *
 * Libère les ressources associées au contrôleur du robot, y compris le tableau
 * des commandes. Cette fonction doit être appelée une fois le contrôleur n'est
 * plus nécessaire pour éviter les fuites de mémoire.
 *
 * @param controller Un pointeur vers une instance de `RobotController` à détruire.
 */
void CONTROLLER_detruireRobotController(RobotController* controller);

/**
 * @brief Lit une commande spécifique dans le contrôleur.
 *
 * Permet d'accéder à une commande donnée dans le tableau des commandes du contrôleur.
 *
 * @param controller Un pointeur vers une instance de `RobotController`.
 * @param index L'index de la commande à lire (doit être compris entre 0 et `numCommands - 1`).
 * @return La commande à l'index spécifié. Retourne `INVALID` si l'index est hors limites.
 */
Command CONTROLLER_readCommand(RobotController* controller, int index);

#endif // ROBOT_CONTROLLER_H
