#include <stdio.h>
#include "coutmin.h"
#include "tuple.h"

void* coutMin(Tuple *list liste,int length){
    int i;
    if (liste != NULL){
        Tuple minimum = liste[0]
        for (i=1;i<= length;i++)
            {
                if (liste[i].cost < minimum.cost)
                {
                    minimum = liste[i];
                }
            }
        return minimum
    }
    return error 


}
