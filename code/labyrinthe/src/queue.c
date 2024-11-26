#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "queue.h"

/**
 * @brief Crée une nouvelle file vide.
 *
 * @return Pointeur vers la structure ConnexionsQueue nouvellement créée.
 */
ConnexionsQueue* createQueue() {
    ConnexionsQueue* queue = (ConnexionsQueue*)malloc(sizeof(ConnexionsQueue));
    if (!queue) {
        printf("Memory allocation error for the queue.\n");
        exit(1); // Stop on allocation failure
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
bool isEmpty(const ConnexionsQueue* queue) {
    return (*queue).size == 0;
}

/**
 * @brief Ajoute un élément à la file.
 *
 * @param queue Pointeur vers la file.
 * @param element L'élément à ajouter à la file.
 */
void enqueue(ConnexionsQueue* queue, Element element) {
    // Create a new element for the connection
    Element* newElement = (Element*)malloc(sizeof(Element));
    if (!newElement) {
        printf("Memory allocation error for a new element.\n");
        exit(1);
    }
    (*newElement).connexion = element.connexion;
    (*newElement).nextElement = NULL;

    // Add the new element to the end of the queue
    if (isEmpty(queue)) {
        (*queue).front = newElement;
        (*queue).rear = newElement;
    } else {
        (*(*queue).rear).nextElement = newElement;
        (*queue).rear = newElement;
    }

    (*queue).size++;
}

/**
 * @brief Retire et retourne l'élément en début de file.
 *
 * @param queue Pointeur vers la file.
 * @return L'élément retiré.
 */
Element dequeue(ConnexionsQueue* queue) {
    if (isEmpty(queue)) {
        printf("The queue is empty. Cannot dequeue.\n");
        exit(1); // Stop on error
    }

    Element* removedElement = (*queue).front;
    Element element = *removedElement;

    (*queue).front = (*removedElement).nextElement;
    if ((*queue).front == NULL) {
        (*queue).rear = NULL; // If the queue is empty after dequeue
    }

    free(removedElement);
    (*queue).size--;
    return element;
}

/**
 * @brief Libère la mémoire utilisée par la file.
 *
 * @param queue Pointeur vers la file.
 */
void destroyQueue(ConnexionsQueue* queue) {
    while (!isEmpty(queue)) {
        dequeue(queue); // Dequeue all elements
    }
    free(queue); // Free the queue structure itself
}

/**
 * @brief Retourne la taille actuelle de la file.
 *
 * @param queue Pointeur vers la file.
 * @return La taille de la file.
 */
int queueSize(const ConnexionsQueue* queue) {
    return (*queue).size;
}



