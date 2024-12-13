#include <stdio.h>
#include "costMin.h"

void* costMin(Queue* queue) {
    if (QUEUE_isEmpty(queue)) {
        return NULL;  // Return NULL if the queue is empty
    }

    Queue tempQueue = { NULL, NULL, 0 };  // Temporary queue to hold elements while processing
    Tuple* minimum = (Tuple*)QUEUE_dequeue(queue);  // Initialize 'minimum' with the first element
    QUEUE_enqueue(&tempQueue, minimum);  // Add the first element to the temporary queue

    // Process the rest of the elements
    while (!QUEUE_isEmpty(queue)) {
        Tuple* element = (Tuple*)QUEUE_dequeue(queue);
        QUEUE_enqueue(&tempQueue, element);

        // Compare and update the minimum cost element
        if (element->cost < minimum->cost) {
            minimum = element;  // Update minimum to the current element if its cost is lower
        }
    }

    // Restore the original queue by copying from tempQueue
    *queue = tempQueue;
    
    // Destroy the temporary queue as we no longer need it
    QUEUE_destroyQueue(&tempQueue);

    return minimum;  // Return the element with the minimum cost
}

