#include "fileReader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Direction READER_giveDirection(char d) {
    switch (d) { 
        case 'G':
            return LEFT;
        case 'D':
            return RIGHT;
        case 'H':
            return UP;
        case 'B':
            return DOWN;
        default:
            return INVALID_DIRECTION;
    }
}

int READER_labyrinth(const char* filePath, int* width, int* height, int* entry, int* exit, Direction* initialDir, Direction* finalDir, Queue* queue) {
    FILE* file = fopen(filePath, "r");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    char line[256];

    if (fgets(line, sizeof(line), file) != NULL) {
        *width = atoi(line);  
        *height = atoi(line);  
    }

    if (fgets(line, sizeof(line), file) != NULL) {
        char currentDir;
        sscanf(line, "%d%c", entry, &currentDir);  
        *initialDir = READER_giveDirection(currentDir);
    }

    if (fgets(line, sizeof(line), file) != NULL) {
        char currentDir;
        sscanf(line, "%d%c", exit, &currentDir);  
        *finalDir = READER_giveDirection(currentDir);
    }

    unsigned int box1, box2;
    while (fscanf(file, "%u-%u", &box1, &box2) == 2) {
        Connection* connection = (Connection*)malloc(sizeof(Connection));
        connection->box1 = box1;
        connection->box2 = box2;
        QUEUE_enqueue(queue, connection);
    }

    fclose(file);
    return 0;
}
