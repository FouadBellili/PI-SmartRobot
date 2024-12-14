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
