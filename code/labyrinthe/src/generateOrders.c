#include "generateOrders.h"
#include "parseFileToConnections.h"
#include "pathFinder.h"
#include "directionsToInstruction.h"
#include "labyrinth.h"

Queue* generateOrders(const char* filepath, Direction entryDirection, Direction exitDirection) {
    unsigned int width, height, entryCell, exitCell;

    // Lire les données du fichier et obtenir les connexions
    Queue* connectionQueue = parseFileToConnections(filepath, &width, &entryCell, &exitCell);
    if (!connectionQueue) {
        printf("Error: Could not parse the labyrinth file.\n");
        return NULL;
    }

    // Créer un labyrinthe à partir des connexions chargées
    Labyrinth* laby = LABYRINTH_generateLabyrinthe(width, height, entryCell, exitCell, connectionQueue);
    if (!laby) {
        printf("Error: Could not generate the labyrinth.\n");
        QUEUE_destroyQueue(connectionQueue);  // Libérer la mémoire de la queue de connexions
        return NULL;
    }

    // Utiliser pathFinder pour obtenir le chemin
    Queue* path = pathFinder(laby);
    if (!path) {
        printf("Error: No path found in the labyrinth.\n");
        free(laby);  // Libérer la mémoire du labyrinthe
        QUEUE_destroyQueue(connectionQueue);  // Libérer la mémoire de la queue de connexions
        return NULL;
    }

    // Créer une nouvelle queue pour les instructions
    Queue* instructions = QUEUE_createQueue();
    if (!instructions) {
        QUEUE_destroyQueue(path); // Libérer la mémoire de path si échec de la création des instructions
        free(laby);  // Libérer la mémoire du labyrinthe
        QUEUE_destroyQueue(connectionQueue);  // Libérer la mémoire de la queue de connexions
        return NULL;
    }

    unsigned int currentCell = laby->entryCell; // Cellule de départ
    unsigned int targetCell = laby->exitCell;  // Cellule d'arrivée

    // On continue à générer des instructions tant qu'on n'a pas atteint la cible
    while (!QUEUE_isEmpty(path)) {
        unsigned int* nextCellPtr = (unsigned int*)QUEUE_dequeue(path); // Défile la cellule suivante
        if (!nextCellPtr) {
            break; // Si la file est vide, sortir de la boucle
        }
        unsigned int nextCell = *nextCellPtr;

        // Calculer l'instruction pour passer de currentCell à nextCell
        Instruction* instruction = (Instruction*)malloc(sizeof(Instruction));
        if (!instruction) {
            QUEUE_destroyQueue(instructions); // Libérer la mémoire en cas d'échec
            QUEUE_destroyQueue(path); // Libérer la mémoire de path
            free(laby); // Libérer la mémoire du labyrinthe
            QUEUE_destroyQueue(connectionQueue); // Libérer la mémoire de la queue de connexions
            return NULL;
        }

        // Convertir la direction en instruction
        *instruction = giveInstruction(*laby, currentCell, nextCell, entryDirection);
        QUEUE_enqueue(instructions, instruction); // Ajouter l'instruction à la queue

        // Si l'instruction est un virage (TG ou TD), on ne met pas à jour la cellule
        if (*instruction == TG || *instruction == TD) {
            // Pas de changement de cellule, on garde `currentCell`
        } else if (*instruction == AV) {
            // Si l'instruction est AV, on met à jour `currentCell`
            currentCell = nextCell;
        }

        // Mettre à jour la direction d'entrée pour le prochain mouvement
        entryDirection = directionsToInstruction(entryDirection, exitDirection);
    }

    // Libérer la mémoire de path après utilisation
    QUEUE_destroyQueue(path);

    // Retourner la queue d'instructions générées
    return instructions;
}

