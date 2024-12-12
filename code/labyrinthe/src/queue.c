#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "queue.h"

/**
 * @brief Crée une nouvelle file vide.
 *
 * @return Pointeur vers la structure ConnexionsQueue créée.
 */
Queue* QUEUE_createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if (!queue) {
        printf("Memory allocation error for the queue.\n");
        return NULL;
    }
    (*queue).front = NULL;
    (*queue).rear = NULL;
    (*queue).size = 0;
    return queue;
}

/**
 * @brief Vérifie si la file est vide.
 *
 * @param queue Pointeur vers la file.
 * @return true si la file est vide, sinon false.
 */

bool QUEUE_isEmpty(Queue* queue) {
    return queue->size == 0;
}

/**
 * @brief Ajoute un élément à la file.
 *
 * @param queue Pointeur vers la file.
 * @param element L'élément à ajouter à la file.
 */


void QUEUE_enqueue(Queue* queue, Element element) {
    Element* newElement = (Element*)malloc(sizeof(Element));
    if (newElement == NULL) return;
    newElement->connection = element.connection;
    newElement->nextElement = NULL;

    if (queue->rear == NULL) {
        queue->front = queue->rear = newElement;
    } else {
        queue->rear->nextElement = newElement;
        queue->rear = newElement;
    }
    queue->size++;
}

/**
 * @brief Retire et retourne l'élément en début de file.
 *
 * @param queue Pointeur vers la file.
 * @return L'élément retiré.
 */
Element QUEUE_dequeue(Queue* queue) {
    if (QUEUE_isEmpty(queue)) {
        Element emptyElement = {0};
        return emptyElement;
    }
    Element* temp = queue->front;
    Element element = *temp;
    queue->front = queue->front->nextElement;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    queue->size--;
    return element;
}
/**
 * @brief Libère la mémoire utilisée par la file.
 *
 * @param queue Pointeur vers la file.
 */
void QUEUE_destroyQueue(Queue* queue) {
    while (!QUEUE_isEmpty(queue)) {
        QUEUE_dequeue(queue); 
    }
    free(queue); 
}

/**
 * @brief Retourne la taille actuelle de la file.
 *
 * @param queue Pointeur vers la file.
 * @return La taille de la file.
 */
int QUEUE_queueSize(Queue* queue) {
    return queue->size;
}
