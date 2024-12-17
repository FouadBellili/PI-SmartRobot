#ifndef PATHFINDER_H
#define PATHFINDER_H

#include <stdio.h>
#include "tuple.h"
#include "costMin.h"
#include "reconstruct.h"
#include "heuristicFunction.h"
#include "queue.h"
#include "labyrinth.h"
#include "isPresent.h"

// Déclaration des nouvelles fonctions
int* initializePredecessorArray(size_t numCells);
Queue* createAndInitializeOpenQueue(unsigned int start);
Queue* exploreLabyrinth(Labyrinth* laby, Queue* openQueue, int* predecessor, unsigned int start, unsigned int end);
void processNeighbors(Labyrinth* laby, Queue* openQueue, int* predecessor, unsigned int currentCell);
Queue* reconstructPath(int* predecessor, unsigned int start, unsigned int end);

// Déclaration de la fonction principale
Queue* pathFinder(Labyrinth* laby);

#endif // PATHFINDER_H
