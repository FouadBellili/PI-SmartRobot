#ifndef FILE_READER_H
#define FILE_READER_H

#include "direction.h"
#include "queue.h"

void READER_labyrinthe(const char* filePath, int* width, int* height, int* entry, int* exit, Direction* initialDir, Direction* finalDir, Queue* queue);


#endif