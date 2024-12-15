#include <stdio.h>
#include <stdlib.h>
#include "pathFinder.h"
#include "labyrinth.h"
#include "queue.h"
#include "parseFileToConnections.h"

int main(int argc, char* argv[]) {
    // Vérification des arguments
    if (argc < 2) {
        printf("Usage: %s <labyrinth_file>\n", argv[0]);
        return 1;
    }

    unsigned int width, entryCell, exitCell;
    // Lire les données du fichier et obtenir les connexions
    Queue* connectionQueue = parseFileToConnections(argv[1], &width, &entryCell, &exitCell);
    if (!connectionQueue) {
        printf("Error: Could not parse the labyrinth file.\n");
        return 1;
    }

    unsigned int height = width; // On suppose que le labyrinthe est carré
    // Générer le labyrinthe
    Labyrinth* laby = LABYRINTH_generateLabyrinthe(width, height, entryCell, exitCell, connectionQueue);
    if (!laby) {
        printf("Error: Could not generate labyrinth.\n");
        QUEUE_destroyQueue(connectionQueue);
        return 1;
    }

    // Affichage des informations sur le labyrinthe généré
    printf("Labyrinth generated successfully:\n");
    printf("Width: %u\n", laby->width);
    printf("Height: %u\n", laby->height);
    printf("Entry Cell: %u\n", laby->entryCell);
    printf("Exit Cell: %u\n", laby->exitCell);

    // Récupérer et afficher les cellules accessibles
    size_t numAccessibleCells;
    unsigned int* accessibleCells = LABYRINTH_accessibleCells(laby, entryCell, &numAccessibleCells);
    printf("Accessible Cells from Entry Cell %u:\n", entryCell);
    for (size_t i = 0; i < numAccessibleCells; i++) {
        printf("%u ", accessibleCells[i]);
    }
    printf("\n");

    // Tester le pathFinder pour trouver un chemin dans le labyrinthe
    Queue* path = pathFinder(laby);
    if (path != NULL) {
        printf("Path found: ");
        while (!QUEUE_isEmpty(path)) {
            int* cellPtr = (int*)QUEUE_dequeue(path);  // Déqueue chaque cellule du chemin
            if (cellPtr) {
                printf("%d ", *cellPtr);
                free(cellPtr);  // Libérer chaque cellule du chemin
            }
        }
        printf("\n");
        QUEUE_destroyQueue(path);  // Libérer la file du chemin
    } else {
        printf("No path found.\n");
    }

    // Libération de la mémoire utilisée
    free(laby->accessibleCells);  // Libérer les cellules accessibles
    free(laby);  // Libérer la mémoire du labyrinthe
    QUEUE_destroyQueue(connectionQueue);  // Libérer la mémoire des connexions

    return 0;
}

