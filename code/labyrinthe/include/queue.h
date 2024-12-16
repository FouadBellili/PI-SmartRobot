#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

/**
 * @brief Structure représentant une liste chaînée d'éléments.
 */
// test
typedef struct Element {
    void* data; 
    struct Element* nextElement;  ///< Pointeur vers l’élément suivant
} Element;

/**
 * @brief Structure représentant une file générique.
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
Queue* QUEUE_createQueue();

/**
 * @brief Vérifie si la file est vide.
 *
 * @param file Pointeur vers la file.
 * @return true si la file est vide, sinon false.
 */
bool QUEUE_isEmpty(Queue* queue);

/**
 * @brief Ajoute un élément à la file.
 *
 * @param file Pointeur vers la file.
 * @param valeur La valeur à ajouter à la file.
 */
int QUEUE_enqueue(Queue* queue, void* data);

/**
 * @brief Retire et retourne l'élément en début de file.
 *
 * @param file Pointeur vers la file.
 * @return La valeur de l'élément retiré.
 */
void* QUEUE_dequeue(Queue* queue);

/**
 * @brief Libère la mémoire utilisée par la file.
 *
 * @param file Pointeur vers la file.
 */
void QUEUE_destroyQueue(Queue* queue);

/**
 * @brief Retourne la taille actuelle de la file.
 *
 * @param file Pointeur vers la file.
 * @return La taille de la file.
 */
int QUEUE_queueSize(Queue* queue);

Queue* reverseQueue(Queue* originalQueue);

#endif // QUEUE_H



