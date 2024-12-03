#include <stdio.h>
#include "fonctionHeuristique.h"

int fonctionHeuristique(labyrinth Labyrinth,int case1 , int case2){
    int height= Labyrinth.height;
    int width=Labyrinth.width;
    int x1 = case1 / width;
    int x2 = case2 / width;
    int y1 = case1 % height;
    int y2 = case2 % height;
    return abs(x1-x2) + abs(y1-y2)
}
