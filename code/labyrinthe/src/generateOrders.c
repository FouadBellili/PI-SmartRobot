#include "generateOrders.h"
#include "parseFileToConnections.h"
#include "pathFinder.h"
#include "giveInstruction.h"
#include "labyrinth.h"

// Fonction pour lire les données du fichier et obtenir les connexions
Queue* loadConnections(const char* filepath, unsigned int* width, unsigned int* height, unsigned int* entryCell, unsigned int* exitCell) {
    Queue* connectionQueue = parseFileToConnections(filepath, width, entryCell, exitCell);
    if (!connectionQueue) {
        printf("Error: Could not parse the labyrinth file.\n");
    }
    return connectionQueue;
}

// Fonction pour créer un labyrinthe à partir des connexions chargées
Labyrinth* createLabyrinth(unsigned int width, unsigned int height, unsigned int entryCell, unsigned int exitCell, Queue* connectionQueue) {
    Labyrinth* laby = LABYRINTH_generateLabyrinthe(width, height, entryCell, exitCell, connectionQueue);
    if (!laby) {
        printf("Error: Could not generate the labyrinth.\n");
    }
    return laby;
}

// Fonction pour obtenir le chemin dans le labyrinthe
Queue* findPath(Labyrinth* laby) {
    Queue* path = pathFinder(laby);
    if (!path) {
        printf("Error: No path found in the labyrinth.\n");
    }
    return path;
}

// Fonction pour inverser le chemin
Queue* reversePath(Queue* path) {
    Queue* reversedPath = reverseQueue(path);
    if (!reversedPath) {
        printf("Error: Could not reverse the path.\n");
    }
    return reversedPath;
}

// Fonction pour vérifier si une cellule a seulement deux voisines formant une ligne droite
bool isStraightLine(const Labyrinth* laby, unsigned int cell) {
    size_t numAccessibleCells;
    unsigned int* accessibleCells = LABYRINTH_accessibleCells(laby, cell, &numAccessibleCells);

    if (numAccessibleCells != 2) {
        free(accessibleCells);
        return false;
    }

    // Vérifier si les deux cellules accessibles forment une ligne droite
    Direction dir1 = directionTarget(*laby, cell, accessibleCells[0]);
    Direction dir2 = directionTarget(*laby, cell, accessibleCells[1]);

    free(accessibleCells);

    return (dir1 == UP && dir2 == DOWN) || (dir1 == DOWN && dir2 == UP) ||
           (dir1 == RIGHT && dir2 == LEFT) || (dir1 == LEFT && dir2 == RIGHT);
}

Queue* createInstructionsQueue() {
    Queue* instructions = QUEUE_createQueue();
    if (!instructions) {
        printf("Error: Could not create instructions queue.\n");
    }
    return instructions;
}

void addInitialInstruction(Queue* instructions) {
    Instruction* instruction_temp = (Instruction*)malloc(sizeof(Instruction));
    *instruction_temp = AV;
    QUEUE_enqueue(instructions, instruction_temp);
}

void processPath(Labyrinth* laby, Queue* instructions, Queue* reversedPath, Direction* currentDirection, unsigned int* currentCell) {
    while (!QUEUE_isEmpty(reversedPath)) {
        unsigned int* nextCellPtr = (unsigned int*)QUEUE_dequeue(reversedPath);
        if (!nextCellPtr) break;

        unsigned int nextCell = *nextCellPtr;
        Direction targetDirection = directionTarget(*laby, *currentCell, nextCell);
        if (targetDirection == INVALID_DIRECTION) {
            printf("Error: Invalid connection between cells %u and %u.\n", *currentCell, nextCell);
            free(nextCellPtr);
            continue;
        }

        Instruction* instruction = (Instruction*)malloc(sizeof(Instruction));
        if (!instruction) {
            printf("Error: Could not allocate memory for instruction.\n");
            free(nextCellPtr);
            continue;
        }

        *instruction = directionsToInstruction(*currentDirection, targetDirection);
        if (*instruction == INVALID_INSTRUCTION) {
            printf("Error: Invalid instruction generated.\n");
            free(instruction);
            free(nextCellPtr);
            continue;
        }

        if (*instruction != AV || !isStraightLine(laby, *currentCell)) {
            QUEUE_enqueue(instructions, instruction);
            if (*instruction == TG || *instruction == TD) {
                Instruction* instruction_temp = (Instruction*)malloc(sizeof(Instruction));
                *instruction_temp = AV;
                QUEUE_enqueue(instructions, instruction_temp);
            }
        } else {
            free(instruction);
        }

        *currentCell = nextCell;
        *currentDirection = targetDirection;
        free(nextCellPtr);
    }
}

void addFinalInstructions(Queue* instructions, Direction currentDirection, Direction exitDirection) {
    Instruction* finalInstruction = (Instruction*)malloc(sizeof(Instruction));
    if (!finalInstruction) {
        printf("Error: Could not allocate memory for final instruction.\n");
        return;
    }

    *finalInstruction = directionsToInstruction(currentDirection, exitDirection);
    if (*finalInstruction == INVALID_INSTRUCTION) {
        printf("Error: Invalid final instruction generated.\n");
        free(finalInstruction);
        return;
    }

    QUEUE_enqueue(instructions, finalInstruction);

    if (*finalInstruction == TG || *finalInstruction == TD) {
        Instruction* finalAvInstruction = (Instruction*)malloc(sizeof(Instruction));
        if (!finalAvInstruction) {
            printf("Error: Could not allocate memory for final AV instruction.\n");
            return;
        }
        *finalAvInstruction = AV;
        QUEUE_enqueue(instructions, finalAvInstruction);
    }
}


// Fonction pour générer les instructions à partir du chemin inversé
Queue* generateInstructions(Labyrinth* laby, Queue* reversedPath, Direction entryDirection, Direction exitDirection) {
    Queue* instructions = createInstructionsQueue();
    if (!instructions) {
        return NULL;
    }

    unsigned int currentCell = laby->entryCell;
    Direction currentDirection = entryDirection;
    QUEUE_dequeue(reversedPath);

    addInitialInstruction(instructions);
    processPath(laby, instructions, reversedPath, &currentDirection, &currentCell);
    addFinalInstructions(instructions, currentDirection, exitDirection);

    return instructions;
}

// Fonction principale pour générer les ordres
Queue* generateOrders(const char* filepath, Direction entryDirection, Direction exitDirection) {
    unsigned int width, height, entryCell, exitCell;

    Queue* connectionQueue = loadConnections(filepath, &width, &height, &entryCell, &exitCell);
    if (!connectionQueue) {
        return NULL;
    }

    Labyrinth* laby = createLabyrinth(width, height, entryCell, exitCell, connectionQueue);
    if (!laby) {
        QUEUE_destroyQueue(connectionQueue);
        return NULL;
    }

    Queue* path = findPath(laby);
    if (!path) {
        free(laby);
        QUEUE_destroyQueue(connectionQueue);
        return NULL;
    }

    Queue* reversedPath = reversePath(path);
    if (!reversedPath) {
        QUEUE_destroyQueue(path);
        free(laby);
        QUEUE_destroyQueue(connectionQueue);
        return NULL;
    }

    QUEUE_destroyQueue(path);

    Queue* instructions = generateInstructions(laby, reversedPath, entryDirection, exitDirection);
    if (!instructions) {
        QUEUE_destroyQueue(reversedPath);
        free(laby);
        QUEUE_destroyQueue(connectionQueue);
        return NULL;
    }

    QUEUE_destroyQueue(reversedPath);
    free(laby);
    QUEUE_destroyQueue(connectionQueue);

    return instructions;
}
