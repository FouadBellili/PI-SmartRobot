#include <stdio.h>
#include "isPresent.h"
#include "Tuple.h"

void* isPresent(Queue queue, Tuple couple) {
    int i;
    for (i=1;i<= queueSize(queue);i++)
    {
        element=dequeue(queue);
        if (element.case == Tuple.case)
        {
            enqueue(queue,element);
            return true 
        }
        enqueue(queue,element);
    }
    return false
}