#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include "connections.h"

/**
 * @brief Structure représentant une liste chaînée d'éléments (de connexions).
 */

typedef struct Element {
    Connection connection;           ///< La connexion entre deux cases
    struct Element* nextElement;  ///< Pointeur vers l’élément suivant
} Element;

/**
 * @brief Structure représentant une file de connexions.
 */

typedef struct ConnectionsQueue {
    Element* front;    ///< Pointeur vers le premier élément de la liste
    Element* rear;    ///< Pointeur vers le dernier élément de la liste (facilite l’ajout)
    unsigned int size; ///< Nombre de connexions dans cette liste
} ConnectionsQueue;

/**
 * @brief Crée une nouvelle file vide.
 *
 * @return Pointeur vers la structure File nouvellement créée.
 */
ConnectionsQueue* createQueue();

/**
 * @brief Vérifie si la file est vide.
 *
 * @param file Pointeur vers la file.
 * @return true si la file est vide, sinon false.
 */
bool isEmpty(const ConnectionsQueue* queue);

/**
 * @brief Ajoute un élément à la file.
 *
 * @param file Pointeur vers la file.
 * @param valeur La valeur à ajouter à la file.
 */
void enqueue(ConnectionsQueue* queue, Element element);

/**
 * @brief Retire et retourne l'élément en début de file.
 *
 * @param file Pointeur vers la file.
 * @return La valeur de l'élément retiré.
 */
Element dequeue(ConnectionsQueue* queue);

/**
 * @brief Libère la mémoire utilisée par la file.
 *
 * @param file Pointeur vers la file.
 */
void destroyQueue(ConnectionsQueue* queue);

/**
 * @brief Retourne la taille actuelle de la file.
 *
 * @param file Pointeur vers la file.
 * @return La taille de la file.
 */
int queueSize(const ConnectionsQueue* queue);

#endif // QUEUE_H



