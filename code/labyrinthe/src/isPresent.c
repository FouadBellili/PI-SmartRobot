#include <stdio.h>
#include "isPresent.h"
#include "Tuple.h"

void* isPresent(Queue queue, Tuple couple) {
    int i;
    for (i=1;i<= QUEUE_queueSize(queue);i++)
    {
        element=QUEUE_dequeue(queue);
        if (element.case == Tuple.case)
        {
            QUEUE_enqueue(queue,element);
            return true 
        }
        QUEUE_enqueue(queue,element);
    }
    return false
}
