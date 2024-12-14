#include <stdio.h>
#include <stdlib.h>
#include "heuristicFunction.h"

int heuristicFunction(Labyrinth labyrinth, int cell1, int cell2){
    int height = labyrinth.height;
    int width = labyrinth.width;
    int x1 = cell1 % width;  
    int y1 = cell1 / width; 
    int x2 = cell2 % width;  
    int y2 = cell2 / width;  

    return abs(x1 - x2) + abs(y1 - y2);
}

