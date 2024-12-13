#include "pathFinder.h"

void* pathFinder(Labyrinth* labyrinth) {

    int end = LABYRINTH_exitCell(labyrinth);
    int start = LABYRINTH_entryCell(labyrinth);
    int predecessor[LABYRINTH_height(labyrinth)*LABYRINTH_width(labyrinth)]={0};
    Queue listO = QUEUE_createQueue();
    Tuple begin;
    begin.cell=start;
    begin.cost=heuristicFunction(labyrinth,start,end);
    QUEUE_enqueue(listO,begin);
    while (!isEmpty(listO)) {
        Tuple current = costMin(listO);
        if (current.cell = end) {
            path = QUEUE_createQueue();
            reconstruct(path*,predecessor,current,start);    
            return *path
        }
        else {
            int neighbors = LABYRINTH_accessibleCells(labyrinth,current.cell);
            int neighbor = labyrinth.numAccessibleCells;
            int i;
            for (i=0; i<= neighbor;i++)
            {
                int tempcost= current.cost + heuristicFunction(labyrinth,neighbors[i],start);
                if (neighbor.cost > tempcost)
                {
                    predecessor[neighbor.cell]=current.cell;
                    neighbor.cost=tempcost;
                    if (!isPresent(listO,neighbor))
                    {
                        QUEUE_enqueue(listO,neighbor);
                    }
                }
            }

        }
    }
}


