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


int QUEUE_enqueue(Queue* queue, void* data) {
	Element* newElement = (Element*)malloc(sizeof(Element));
	if (!newElement) {
		return -1;
	}
	(*newElement).data = data;
	(*newElement).nextElement = NULL;

	if (QUEUE_isEmpty(queue)) {
		(*queue).front = newElement;
		(*queue).rear = newElement;
	} else {
		(*(*queue).rear).nextElement = newElement;
		(*queue).rear = newElement;
	}

	(*queue).size++;
	return 0;
}

/**
 * @brief Retire et retourne l'élément en début de file.
 *
 * @param queue Pointeur vers la file.
 * @return L'élément retiré.
 */
void* QUEUE_dequeue(Queue* queue) {
	if (QUEUE_isEmpty(queue)){
		return NULL;
	}
	
	Element* removedElement = (*queue).front;
	void* data = (*removedElement).data;

	(*queue).front = (*removedElement).nextElement;
	if ((*queue).front == NULL) {
		(*queue).rear = NULL; 
	}
	free(removedElement);
	(*queue).size--;
	return data;
}

/**
 * @brief Libère la mémoire utilisée par la file.
 *
 * @param queue Pointeur vers la file.
 */
void QUEUE_destroyQueue(Queue* queue) {
	while (!QUEUE_isEmpty(queue)) {
		void* data = QUEUE_dequeue(queue); 
		free(data);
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
	return (*queue).size;
}

Queue* reverseQueue(Queue* originalQueue) {
    if (!originalQueue || QUEUE_isEmpty(originalQueue)) {
        return originalQueue; // Si la file est vide ou nulle, rien à inverser
    }

    // Créer une nouvelle file pour stocker les éléments inversés
    Queue* reversedQueue = QUEUE_createQueue();
    if (!reversedQueue) {
        printf("Error: Could not create reversed queue.\n");
        return NULL;
    }

    // Stocker les éléments temporairement dans un tableau
    int size = QUEUE_queueSize(originalQueue);
    void** elements = (void**)malloc(size * sizeof(void*));
    if (!elements) {
        printf("Error: Could not allocate memory for reversing queue.\n");
        return NULL;
    }

    // Déqueue tous les éléments de la file originale dans le tableau
    for (int i = 0; i < size; i++) {
        elements[i] = QUEUE_dequeue(originalQueue);
    }

    // Réenqueue les éléments dans l'ordre inverse
    for (int i = size - 1; i >= 0; i--) {
        QUEUE_enqueue(reversedQueue, elements[i]);
    }

    // Libérer le tableau temporaire
    free(elements);

    return reversedQueue;
}

