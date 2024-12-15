#include <stdio.h>
#include "costMin.h"

void* costMin(Queue* queue) {
    if (QUEUE_isEmpty(queue)) {
        return NULL;
    }

    Queue tempQueue = { NULL, NULL, 0 };
    Tuple* minElement = NULL;
    Tuple* candidate = NULL;

    // Parcourir les éléments pour trouver le coût minimal
    while (!QUEUE_isEmpty(queue)) {
        candidate = (Tuple*)QUEUE_dequeue(queue);
        if (!minElement || candidate->cost < minElement->cost) {
            if (minElement) {
                QUEUE_enqueue(&tempQueue, minElement); // Réinsérer l'ancien minimum
            }
            minElement = candidate; // Nouveau minimum
        } else {
            QUEUE_enqueue(&tempQueue, candidate);
        }
    }

    // Restaurer la file avec les autres éléments
    *queue = tempQueue;

    return minElement; // Le minimum est retiré
}


