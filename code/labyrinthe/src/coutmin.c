#include <stdio.h>
#include "coutmin.h"
#include "tuple.h"

void* coutMin(Queue queue){
    int i;
    Queue temp;
    if (not (isEmpty(queue))){
        Tuple minimum = dequeue(queue);
        enqueue(temp,minimum)
        for (i=1;i<= queueSize(queue);i++)
            {
                Tuple element = dequeue(queue);
                enqueue(temp,element);
                if (minimum.cost > element.cost) 
                {
                    minimum=element;
                } 

            }
        *queue = *temp;
        destroyQueue(temp);
        return minimum
    }
    return error 


}
