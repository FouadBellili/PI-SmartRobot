#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include "connections.h"

/**
 * @brief Structure représentant une liste chaînée d'éléments (de connexions).
 */

typedef struct Element {
    Connection connections;           ///< La connexion entre deux cases
    struct Element* nextElement;  ///< Pointeur vers l’élément suivant
} Element;

/**
 * @brief Structure représentant une file de connexions.
 */

typedef struct Queue {
    Element* front;    ///< Pointeur vers le premier élément de la file
    Element* rear;    ///< Pointeur vers le dernier élément de la file (facilite l’ajout)
    unsigned int size; ///< Nombre d'élements dans cette file
} Queue;

/**
 * @brief Crée une nouvelle file vide.
 *
 * @return Pointeur vers la structure File nouvellement créée.
 */
Queue* createQueue();

/**
 * @brief Vérifie si la file est vide.
 *
 * @param file Pointeur vers la file.
 * @return true si la file est vide, sinon false.
 */
bool isEmpty(unsigned int queueSize);

/**
 * @brief Ajoute un élément à la file.
 *
 * @param file Pointeur vers la file.
 * @param valeur La valeur à ajouter à la file.
 */
void enqueue(Queue* queue, Element element);

/**
 * @brief Retire et retourne l'élément en début de file.
 *
 * @param file Pointeur vers la file.
 * @return La valeur de l'élément retiré.
 */
Element dequeue(Queue* queue);

/**
 * @brief Libère la mémoire utilisée par la file.
 *
 * @param file Pointeur vers la file.
 */
void destroyQueue(Queue* queue);

/**
 * @brief Retourne la taille actuelle de la file.
 *
 * @param file Pointeur vers la file.
 * @return La taille de la file.
 */
int queueSize(Queue* queue);

#endif // QUEUE_H



