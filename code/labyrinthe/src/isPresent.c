#include <stdio.h>
#include <stdbool.h>
#include "isPresent.h"

bool isPresent(Queue* queue, Tuple couple) {
    int i;
    int queueSize = QUEUE_queueSize(queue);
    
    for (i = 1; i <= queueSize; i++) {
        // Récupère un élément de la file
        Tuple* element = (Tuple*) QUEUE_dequeue(queue);  
        if (element == NULL) {
            continue;  // Si la file est vide, passe à l'itération suivante
        }

        // Comparaison des champs
        if (element->cell == couple.cell) {
            // Réinsère l'élément dans la file
            QUEUE_enqueue(queue, element);
            return true;
        }

        // Réinsère l'élément dans la file
        QUEUE_enqueue(queue, element);
    }
    return false;
}
