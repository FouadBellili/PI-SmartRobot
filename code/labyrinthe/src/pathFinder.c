#include <stdlib.h>
#include <stdio.h>
#include "pathFinder.h"
#include "queue.h"
#include "labyrinth.h"
#include "directionTarget.h"

// Fonction pour initialiser le tableau de prédécesseurs
int* initializePredecessorArray(size_t numCells) {
    int* predecessor = (int*)malloc(numCells * sizeof(int));
    if (!predecessor) {
        printf("Memory allocation for predecessor array failed.\n");
        return NULL;
    }
    for (size_t i = 0; i < numCells; i++) {
        predecessor[i] = -1;  // Initialiser à -1 pour indiquer aucun prédécesseur
    }
    return predecessor;
}

// Fonction pour créer et initialiser la file open
Queue* createAndInitializeOpenQueue(unsigned int start) {
    Queue* openQueue = QUEUE_createQueue();
    if (!openQueue) {
        return NULL;
    }

    unsigned int* startCell = malloc(sizeof(unsigned int));
    if (!startCell) {
        QUEUE_destroyQueue(openQueue);
        return NULL;
    }
    *startCell = start;
    QUEUE_enqueue(openQueue, startCell);
    return openQueue;
}

// Fonction pour explorer le labyrinthe
Queue* exploreLabyrinth(Labyrinth* laby, Queue* openQueue, int* predecessor, unsigned int start, unsigned int end) {
    while (!QUEUE_isEmpty(openQueue)) {
        unsigned int* currentCell = (unsigned int*)QUEUE_dequeue(openQueue);
        if (!currentCell) {
            continue;
        }

        if (*currentCell == end) {
            return reconstructPath(predecessor, start, end);
        }

        processNeighbors(laby, openQueue, predecessor, *currentCell);
    }
    return NULL;
}

// Fonction pour traiter les voisins
void processNeighbors(Labyrinth* laby, Queue* openQueue, int* predecessor, unsigned int currentCell) {
    size_t numNeighbors = 0;
    unsigned int* neighbors = LABYRINTH_accessibleCells(laby, currentCell, &numNeighbors);
    for (size_t i = 0; i < numNeighbors; i++) {
        unsigned int neighborCell = neighbors[i];
        if (predecessor[neighborCell] == -1) {
            predecessor[neighborCell] = currentCell;
            unsigned int* neighborPtr = malloc(sizeof(unsigned int));
            if (!neighborPtr) {
                free(predecessor);
                QUEUE_destroyQueue(openQueue);
                exit(1);
            }
            *neighborPtr = neighborCell;
            QUEUE_enqueue(openQueue, neighborPtr);
        }
    }
    free(neighbors);
}

// Fonction pour reconstruire le chemin
Queue* reconstructPath(int* predecessor, unsigned int start, unsigned int end) {
    Queue* path = QUEUE_createQueue();
    unsigned int current = end;
    while (current != start) {
        unsigned int* cellPtr = malloc(sizeof(unsigned int));
        if (!cellPtr) {
            QUEUE_destroyQueue(path);
            return NULL;
        }
        *cellPtr = current;
        QUEUE_enqueue(path, cellPtr);
        current = predecessor[current];
    }

    unsigned int* startPtr = malloc(sizeof(unsigned int));
    if (!startPtr) {
        QUEUE_destroyQueue(path);
        return NULL;
    }
    *startPtr = start;
    QUEUE_enqueue(path, startPtr);
    return path;
}

// Fonction principale pathFinder
Queue* pathFinder(Labyrinth* laby) {
    if (!laby) {
        return NULL;
    }

    unsigned int start = laby->entryCell;
    unsigned int end = laby->exitCell;

    int* predecessor = initializePredecessorArray(laby->numAccessibleCells);
    if (!predecessor) {
        return NULL;
    }

    Queue* openQueue = createAndInitializeOpenQueue(start);
    if (!openQueue) {
        free(predecessor);
        return NULL;
    }

    Queue* path = exploreLabyrinth(laby, openQueue, predecessor, start, end);

    free(predecessor);
    QUEUE_destroyQueue(openQueue);
    return path;
}
