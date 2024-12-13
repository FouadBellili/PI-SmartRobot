#include "reconstruct.h"

void*  reconstruct(Queue* path, int *list predecessor, int current, int start){

    if (current == start)
        {
            QUEUE_enqueue(path,current);
        }
    else
        {
            QUEUE_enqueue(path,current);
            reconstruct(path,predecessor,predecessor[current],start);
        }
}
