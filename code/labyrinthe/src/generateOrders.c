#include "generateOrders.h"
#include "parseFileToConnections.h"
#include "pathFinder.h"
#include "giveInstruction.h"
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
        QUEUE_destroyQueue(connectionQueue);
        return NULL;
    }

    // Utiliser pathFinder pour obtenir le chemin
    Queue* path = pathFinder(laby);
    if (!path) {
        printf("Error: No path found in the labyrinth.\n");
        free(laby);
        QUEUE_destroyQueue(connectionQueue);
        return NULL;
    }

    // Inverser le chemin pour aller de l'entrée vers la sortie
    Queue* reversedPath = reverseQueue(path);
    if (!reversedPath) {
        printf("Error: Could not reverse the path.\n");
        QUEUE_destroyQueue(path);
        free(laby);
        QUEUE_destroyQueue(connectionQueue);
        return NULL;
    }

    // Libérer la queue originale après inversion
    QUEUE_destroyQueue(path);

    // Créer une queue pour stocker les instructions
    Queue* instructions = QUEUE_createQueue();
    if (!instructions) {
        printf("Error: Could not create instructions queue.\n");
        QUEUE_destroyQueue(reversedPath);
        free(laby);
        QUEUE_destroyQueue(connectionQueue);
        return NULL;
    }

    unsigned int currentCell = laby->entryCell; // Cellule de départ
    Direction currentDirection = entryDirection;
    QUEUE_dequeue(reversedPath); // Direction actuelle au départ
    
    Instruction* instruction_temp = (Instruction*)malloc(sizeof(Instruction));
    *instruction_temp = AV;
    QUEUE_enqueue(instructions, instruction_temp);

    // Générer les instructions à partir du chemin inversé
    while (!QUEUE_isEmpty(reversedPath)) {
        unsigned int* nextCellPtr = (unsigned int*)QUEUE_dequeue(reversedPath);
        if (!nextCellPtr) {
            break;
        }
        unsigned int nextCell = *nextCellPtr;

        // Calculer la direction cible pour passer de la cellule actuelle à la suivante
        Direction targetDirection = directionTarget(*laby, currentCell, nextCell);
        if (targetDirection == INVALID_DIRECTION) {
            printf("Error: Invalid connection between cells %u and %u.\n", currentCell, nextCell);
            free(nextCellPtr);
            continue;
        }

        // Créer une instruction en fonction des directions
        Instruction* instruction = (Instruction*)malloc(sizeof(Instruction));
        if (!instruction) {
            printf("Error: Could not allocate memory for instruction.\n");
            free(nextCellPtr);
            continue;
        }

        *instruction = directionsToInstruction(currentDirection, targetDirection);
        if (*instruction == INVALID_INSTRUCTION) {
            printf("Error: Invalid instruction generated.\n");
            free(instruction);
            free(nextCellPtr);
            continue;
        }

	else if (*instruction == AV) {
        // Ajouter l'instruction à la queue
        QUEUE_enqueue(instructions, instruction);}
        
        else if (*instruction == TG || *instruction == TD) {
        QUEUE_enqueue(instructions, instruction);
            Instruction* instruction_temp = (Instruction*)malloc(sizeof(Instruction));
   	    *instruction_temp = AV;
            QUEUE_enqueue(instructions, instruction_temp);}

        // Mettre à jour la cellule et la direction actuelles
        currentCell = nextCell;
        currentDirection = targetDirection;

        free(nextCellPtr);
    }

    // Libérer la queue inversée après traitement
    QUEUE_destroyQueue(reversedPath);

    // Libérer les ressources inutilisées
    free(laby);
    QUEUE_destroyQueue(connectionQueue);

    // Retourner la queue contenant les instructions
    return instructions;
}
