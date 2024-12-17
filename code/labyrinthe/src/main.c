#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "directionsToInstruction.h"
#include "parseFileToConnections.h"
#include "labyrinth.h"
#include "generateOrders.h"  // Inclure la fonction pour générer les ordres

int main(int argc, char* argv[]) {
    // Vérification des arguments
    if (argc < 2) {
        printf("Usage: %s <labyrinth_file>\n", argv[0]);
        return 1;
    }

    // Générer les ordres (instructions) pour parcourir le labyrinthe
    Direction entryDirection = RIGHT;  // Exemple de direction d'entrée
    Direction exitDirection = RIGHT; // Exemple de direction de sortie
    Queue* orders = generateOrders(argv[1], entryDirection, exitDirection);

    // Vérifier si la génération des ordres a réussi
    if (orders == NULL) {
        printf("Error: Could not generate orders.\n");
        return 1;
    }

    // Afficher les instructions contenues dans la queue
    printf("Instructions generated:\n");
    while (!QUEUE_isEmpty(orders)) {
        Instruction* instr = (Instruction*)QUEUE_dequeue(orders);
        if (instr != NULL) {
            // Afficher l'instruction en fonction de sa valeur
            switch (*instr) {
                case AV:
                    printf("AV\n");
                    break;
                case TG:
                    printf("TG\n");
                    break;
                case TD:
                    printf("TD\n");
                    break;
                case INVALID_INSTRUCTION:
                    printf("Invalid instruction\n");
                    break;
                default:
                    printf("Unknown instruction\n");
                    break;
            }
            free(instr);  // Libérer la mémoire de l'instruction après l'avoir affichée
        }
    }

    // Libérer la mémoire de la queue d'instructions
    QUEUE_destroyQueue(orders);

    // Générer et afficher le chemin trouvé par pathFinder
    unsigned int width, height, entryCell, exitCell;
    Queue* connectionQueue = parseFileToConnections(argv[1], &width, &entryCell, &exitCell);
    if (!connectionQueue) {
        printf("Error: Could not parse the labyrinth file.\n");
        return 1;
    }

    // Créer un labyrinthe à partir des connexions chargées
    Labyrinth* laby = LABYRINTH_generateLabyrinthe(width, height, entryCell, exitCell, connectionQueue);
    if (!laby) {
        printf("Error: Could not generate the labyrinth.\n");
        QUEUE_destroyQueue(connectionQueue);  // Libérer la mémoire de la queue de connexions
        return 1;
    }

    // Utiliser pathFinder pour obtenir le chemin
    Queue* path = reverseQueue(pathFinder(laby));
    if (path != NULL) {
        printf("Path found: ");
        while (!QUEUE_isEmpty(path)) {
            unsigned int* cellPtr = (unsigned int*)QUEUE_dequeue(path);  // Défile chaque cellule du chemin
            if (cellPtr) {
                printf("%u ", *cellPtr); // Affichage de la cellule
                free(cellPtr);  // Libérer chaque cellule du chemin après affichage
            }
        }
        printf("\n");

        // Libérer la mémoire utilisée par le chemin
        QUEUE_destroyQueue(path);  // Libérer la file du chemin
    } else {
        printf("No path found.\n");
    }

    // Libération de la mémoire utilisée
    free(laby); // Libérer la mémoire allouée pour le labyrinthe
    QUEUE_destroyQueue(connectionQueue); // Libérer la mémoire de la queue de connexions
    return 0;
}

