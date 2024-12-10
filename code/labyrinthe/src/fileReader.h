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

int READER_labyrinthe(const char* filePath, int* width, int* height, int* entry, int* exit, Direction* initialDir, Direction* finalDir, Queue* queue) {
    FILE* file = fopen(filePath, "r");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    char line[256];

    if (fgets(line, sizeof(line), file) != NULL) {
        *width = atoi(line);  
        *height = atoi(strchr(line, ' ') + 1);  
    }

    if (fgets(line, sizeof(line), file) != NULL) {
        char currentDir;
        sscanf(line, "%d %c", entry, &currentDir);  
        *initialDir = READER_giveDirection(currentDir);
    }

    if (fgets(line, sizeof(line), file) != NULL) {
        char currentDir;
        sscanf(line, "%d %c", exit, &currentDir);  
        *finalDir = READER_giveDirection(currentDir);
    }

    fclose(file);
    return 0;
}
