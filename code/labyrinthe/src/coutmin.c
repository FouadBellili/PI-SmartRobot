#include <stdio.h>
#include "coutmin.h"
#include "tuple.h"

void* coutMin(Queue queue){
    int i;
    Queue temp;
    if (not (QUEUE_isEmpty(queue))){
        Tuple minimum = QUEUE_dequeue(queue);
        QUEUE_enqueue(temp,minimum)
        for (i=1;i<= QUEUE_queueSize(queue);i++)
            {
                Tuple element = QUEUE_dequeue(queue);
                QUEUE_enqueue(temp,element);
                if (minimum.cost > element.cost) 
                {
                    minimum=element;
                } 

            }
        *queue = *temp;
        QUEUE_destroyQueue(temp);
        return minimum
    }
    return error 


}
