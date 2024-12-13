#ifndef FILE_READER_H
#define FILE_READER_H

#include "direction.h"
#include "queue.h"
#include "connections.h"

int READER_labyrinth (const char* filePath, int* width, int* height, int* entry, int* exit, Direction* initialDir, Direction* finalDir, Queue* queue);


#endif
