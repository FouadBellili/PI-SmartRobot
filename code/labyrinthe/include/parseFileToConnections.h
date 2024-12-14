#ifndef PARSEFILE_H
#define PARSEFILE_H

#include "labyrinth.h"
#include "queue.h"

Queue* parseFileToConnections(const char* filepath, unsigned int* width, unsigned int* entryCell, unsigned int* exitCell);

#endif
