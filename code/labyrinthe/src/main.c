#include <stdio.h>
#include <stdlib.h>
#include "pathFinder.h"
#include "labyrinth.h"
#include "queue.h"

int main() {
    Labyrinth laby;
    
    // Lire le labyrinthe à partir du fichier
    if (parseFileToLabyrinth("labyrinth.txt", &laby) == NULL) {
        printf("Error: Could not parse the labyrinth file.\n");
        return 1;
    }

    // Test de pathFinder
    Queue* path = pathFinder(&laby);

    // Affichage du résultat
    if (path != NULL) {
        printf("Path found: ");
        while (!isEmpty(path)) {
            int cell = *(int*)QUEUE_dequeue(path); // Déqueue chaque cellule
            printf("%d ", cell);
        }
        printf("\n");
        free(path);
    } else {
        printf("No path found.\n");
    }

    free(laby.accessibleCells);
    return 0;
}
