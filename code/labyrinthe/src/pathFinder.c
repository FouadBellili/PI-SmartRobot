#include <stdlib.h>
#include <stdio.h>
#include "pathFinder.h"
#include "queue.h"
#include "labyrinth.h"

Queue* pathFinder(Labyrinth* laby) {
    if (!laby) {
        return NULL;
    }

    unsigned int start = laby->entryCell;
    unsigned int end = laby->exitCell;

    // Allocation pour le tableau de prédécesseurs
    size_t numCells = laby->numAccessibleCells;
    int* predecessor = (int*)malloc(numCells * sizeof(int));
    if (!predecessor) {
        printf("Memory allocation for predecessor array failed.\n");
        return NULL;
    }
    for (size_t i = 0; i < numCells; i++) {
        predecessor[i] = -1;  // Initialiser à -1 pour indiquer aucun prédécesseur
    }

    // Crée la file open
    Queue* openQueue = QUEUE_createQueue();
    if (!openQueue) {
        free(predecessor);
        return NULL;
    }

    // Enfiler la cellule de départ
    unsigned int* startCell = malloc(sizeof(unsigned int));
    if (!startCell) {
        QUEUE_destroyQueue(openQueue);
        free(predecessor);
        return NULL;
    }
    *startCell = start;
    QUEUE_enqueue(openQueue, startCell);

    // Explorer le labyrinthe
    while (!QUEUE_isEmpty(openQueue)) {
        unsigned int* currentCell = (unsigned int*)QUEUE_dequeue(openQueue);
        if (!currentCell) {
            continue;
        }

        // Si on a atteint la cellule de sortie
        if (*currentCell == end) {
            // Reconstruct le chemin à partir des prédécesseurs
            Queue* path = QUEUE_createQueue();
            unsigned int current = end;
            while (current != start) {
                unsigned int* cellPtr = malloc(sizeof(unsigned int));
                if (!cellPtr) {
                    QUEUE_destroyQueue(openQueue);
                    free(predecessor);
                    free(path);
                    return NULL;
                }
                *cellPtr = current;
                QUEUE_enqueue(path, cellPtr);
                current = predecessor[current];  // On remonte dans les prédécesseurs
            }

            // Enfiler la cellule de départ
            unsigned int* startPtr = malloc(sizeof(unsigned int));
            if (!startPtr) {
                QUEUE_destroyQueue(openQueue);
                free(predecessor);
                free(path);
                return NULL;
            }
            *startPtr = start;
            QUEUE_enqueue(path, startPtr);

            // Libérer la mémoire
            free(predecessor);
            QUEUE_destroyQueue(openQueue);
            return path;  // Retourner le chemin trouvé
        }

        // Récupérer les voisins accessibles (dans le labyrinthe cassé)
        size_t numNeighbors = 0;
        unsigned int* neighbors = LABYRINTH_accessibleCells(laby, *currentCell, &numNeighbors);
        for (size_t i = 0; i < numNeighbors; i++) {
            unsigned int neighborCell = neighbors[i];

            // Si le voisin n'a pas encore été visité (pas de prédécesseur)
            if (predecessor[neighborCell] == -1) {
                predecessor[neighborCell] = *currentCell;

                // Enfiler ce voisin
                unsigned int* neighborPtr = malloc(sizeof(unsigned int));
                if (!neighborPtr) {
                    free(predecessor);
                    QUEUE_destroyQueue(openQueue);
                    return NULL;
                }
                *neighborPtr = neighborCell;
                QUEUE_enqueue(openQueue, neighborPtr);
            }
        }
        free(neighbors);  // Libérer la mémoire pour les voisins après chaque itération
    }

    // Libérer la mémoire si aucun chemin n'est trouvé
    free(predecessor);
    QUEUE_destroyQueue(openQueue);
    return NULL;
}

