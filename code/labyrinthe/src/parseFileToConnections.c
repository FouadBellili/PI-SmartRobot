#include "labyrinth.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Queue* parseFileToConnections(const char* filepath, unsigned int* width, unsigned int* entryCell, unsigned int* exitCell) {
    FILE* file = fopen(filepath, "r");
    if (!file) {
        return NULL;
    }

    Queue* connectionQueue = QUEUE_createQueue();
    if (!connectionQueue) {
        fclose(file);
        return NULL;
    }

    char line[256];
    int lineIndex = 0;

    while (fgets(line, sizeof(line), file)) {
        if (lineIndex == 0) {
            *width = (unsigned int)atoi(line);
        } else if (lineIndex == 1) {
            *entryCell = (unsigned int)atoi(line);
        } else if (lineIndex == 2) {
            *exitCell = (unsigned int)atoi(line);
        } else if (strchr(line, '-')) {
            char* token = strtok(line, "-");
            unsigned int cell1 = (unsigned int)atoi(token);
            token = strtok(NULL, "-");
            unsigned int cell2 = (unsigned int)atoi(token);

            // Crée une connexion dynamique
            Connection* connectionPtr = malloc(sizeof(Connection));
            if (!connectionPtr) {
                // Gérer une erreur mémoire
                QUEUE_destroyQueue(connectionQueue);
                fclose(file);
                return NULL;
            }
            connectionPtr->cell1 = cell1;
            connectionPtr->cell2 = cell2;

            // Enfile la connexion
            QUEUE_enqueue(connectionQueue, connectionPtr);
        } else if (line[0] == '.') {
            break;
        }
        lineIndex++;
    }

    fclose(file);
    return connectionQueue;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <labyrinth_file>\n", argv[0]);
        return 1;
    }

    unsigned int width, entryCell, exitCell;
    Queue* connectionQueue = parseFileToConnections(argv[1], &width, &entryCell, &exitCell);

    if (!connectionQueue) {
        printf("Error: Could not parse the labyrinth file.\n");
        return 1;
    }

    unsigned int height = width; // Assuming square labyrinth
    Labyrinth* laby = LABYRINTH_generateLabyrinthe(width, height, entryCell, exitCell, connectionQueue);

    if (!laby) {
        printf("Error: Could not generate labyrinth.\n");
        QUEUE_destroyQueue(connectionQueue);
        return 1;
    }

    printf("Labyrinth generated successfully:\n");
    printf("Width: %u\n", laby->width);
    printf("Height: %u\n", laby->height);
    printf("Entry Cell: %u\n", laby->entryCell);
    printf("Exit Cell: %u\n", laby->exitCell);

    size_t numAccessibleCells;
    unsigned int* accessibleCells = LABYRINTH_accessibleCells(laby, &numAccessibleCells);
    printf("Accessible Cells:\n");
    for (size_t i = 0; i < numAccessibleCells; i += 2) {
        printf("%u - %u\n", accessibleCells[i], accessibleCells[i + 1]);
    }

    free(laby->accessibleCells);
    free(laby);
    QUEUE_destroyQueue(connectionQueue);

    return 0;
}

