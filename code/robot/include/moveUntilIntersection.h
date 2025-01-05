#ifndef MOVE_UNTIL_INTERSECTION_H
#define MOVE_UNTIL_INTERSECTION_H

/**
 * @file move_until_intersection.h
 * @brief Interface pour contrôler le déplacement du robot jusqu'à une intersection.
 *
 * Ce fichier contient les prototypes des fonctions nécessaires pour faire avancer
 * le robot jusqu'à ce qu'il atteigne une intersection et stabiliser sa position.
 */

/**
 * @brief Déplace le robot jusqu'à atteindre une intersection.
 *
 * Cette fonction contrôle les moteurs du robot pour avancer en ligne droite.
 * Elle utilise les capteurs pour détecter la présence d'une intersection.
 *
 * @note La logique de détection d'une intersection dépend des capteurs utilisés.
 *       Assurez-vous que les capteurs sont correctement calibrés avant d'utiliser cette fonction.
 */
void moveUntilIntersection();
void stabiliser();

#endif // MOVE_UNTIL_INTERSECTION_H
