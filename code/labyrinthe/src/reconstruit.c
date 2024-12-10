#include <stdio.h>
#include "reconstruit.h"
#include "queue.h"

void*  reconstruit(Queue* path, int *list predecessor, int current, int start){

    if (current == start)
        {
            QUEUE_enqueue(path,current);
        }
    else
        {
            QUEUE_enqueue(path,current);
            reconstruit(path,predecessor,predecessor[current],start);
        }
}
