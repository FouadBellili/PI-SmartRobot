#include <stdio.h>
#include "tuple.h"
#include "coutmin.h"
#include "reconstruit.h"
#include "fonctionHeuristique.h"
#include "queue.h"
#include "labyrinthe.h"
#include "isPresent.h"

void* pathFinder(labyrinthe* maze){

    int end = LABYRINTHE_exitBox(maze);
    int start = LABYRINTHE_entryBox(maze);
    int predecessor[LABYRINTHE_height(maze)*LABYRINTHE_width(maze)]={0};
    Queue listO = QUEUE_createQueue();
    Tuple debut;
    debut.case=start;
    debut.cost=fonctionHeuristique(maze,start,end);
    QUEUE_enqueue(listO,debut);
    while (not(isEmpty(listO))) {
        Tuple current = coutMin(listO);
        if (current.case = end) {
            path= QUEUE_createQueue();
            reconstruct(path*,predecessor,current,start);    
            return *path
        }
        else {
            int neighbors = accessibleCases(maze,current.case);
            int neighbor = maze.nbAccessibleCases;
            int i;
            for (i=0; i<= neighbor;i++)
            {
                int tempcost= current.cost + fonctionHeuristique(maze,neighbors[i],start);
                if (neighbor.cost > tempcost)
                {
                    predecessor[neighbor.case]=current.case;
                    neighbor.cost=tempcost;
                    if (not(isPresent(listO,neighbor)))
                    {
                        QUEUE_enqueue(listO,neighbor);
                    }
                }
            }

        }
    }
}


