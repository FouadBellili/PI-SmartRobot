#include <stdio.h>
#include <stdlib.h>
#include "pathFinder.h"


void* pathFinder(Labyrinth* labyrinth) {
    int end = LABYRINTH_exitCell(labyrinth);
    int start = LABYRINTH_entryCell(labyrinth);

    // Allocation dynamique pour le tableau de prédécesseurs
    size_t numCells = LABYRINTH_height(labyrinth) * LABYRINTH_width(labyrinth);
    int* predecessor = (int*)malloc(numCells * sizeof(int));
    if (!predecessor) {
        printf("Memory allocation for predecessor array failed.\n");
        return NULL;
    }
    for (size_t i = 0; i < numCells; i++) {
        predecessor[i] = -1;  // Initialisation avec -1 pour indiquer pas de prédécesseur
    }

    // Création de la queue
    Queue* listO = QUEUE_createQueue();

    // Initialisation du point de départ
    Tuple begin;
    begin.cell = start;
    begin.cost = heuristicFunction(*labyrinth, start, end);  // Passer l'objet Labyrinth, pas le pointeur
    QUEUE_enqueue(listO, &begin);

    while (!QUEUE_isEmpty(listO)) {
        // Récupère l'élément avec le coût minimal
        Tuple* current = (Tuple*)costMin(listO);  // Récupère le pointeur vers le Tuple
        if (current->cell == end) {
            Queue* path = QUEUE_createQueue();
            reconstruct(path, predecessor, current->cell, start);  // Reconstruire le chemin
            free(predecessor);  // Libérer la mémoire allouée pour predecessor
            return path;  // Retourne le chemin trouvé
        } else {
            // Récupère les voisins accessibles
            size_t numNeighbors = 0;  // Déclaration correcte pour size_t
            int* neighbors = LABYRINTH_accessibleCells(labyrinth, &numNeighbors); // Passage de &numNeighbors

            for (size_t i = 0; i < numNeighbors; i++) {
                int neighborCell = neighbors[i];

                // Calcul du coût pour ce voisin
                int tempCost = current->cost + heuristicFunction(*labyrinth, neighborCell, start);

                // Si le coût du voisin est plus faible, mettre à jour le prédécesseur
                if (predecessor[neighborCell] == -1 || tempCost < current->cost) {
                    predecessor[neighborCell] = current->cell;

                    // Si le voisin n'est pas déjà dans la queue, l'enfiler
                    Tuple* neighbor = (Tuple*)malloc(sizeof(Tuple));
                    if (!neighbor) {
                        printf("Memory allocation for neighbor failed.\n");
                        free(predecessor);
                        return NULL;
                    }

                    neighbor->cell = neighborCell;
                    neighbor->cost = tempCost;

                    if (!isPresent(listO, *neighbor)) {
                        QUEUE_enqueue(listO, neighbor);
                    } else {
                        free(neighbor);
                    }
                }
            }
        }
    }

    free(predecessor);  // Libère la mémoire allouée pour predecessor
    return NULL;  // Si aucun chemin n'est trouvé
}
