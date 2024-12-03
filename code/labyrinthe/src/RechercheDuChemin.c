#include <stdio.h>
#include "tuple.h"
#include "coutmin.h"
#include "reconstruit.h"
#include "getNeighbors.h"
#include "fonctionHeuristique.h"

void* (labyrinth maze){

    int end = labyrinth.caseDeSortie;
    int start = labyrinth.caseDentree
    int predecessor[labyrinth.height*labyrinth.width]={0};
    listO = fileVide();
    Tuple debut;
    debut.case=start;
    debut.cost=fonctionHeuristique(maze,start,end);
    enfiler(listO,debut);
    while (not(isEmpty(listO))) {
        Tuple current = coutMin(listO);
        if current.case = end {
            path= EmptyQueue();
            return reconstruct(path,predecessor,current,start)
        }
        else {
            int neighbors = getNeighbors(maze,current.case)
            for (neighbor)

        }
    }

int path[10] = {0};
}


