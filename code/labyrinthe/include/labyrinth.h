#ifndef LABYRINTH_H
#define LABYRINTH_H
#include "connections.h"
#include "queue.h"
#include <stddef.h>

typedef struct {
    unsigned int width;
    unsigned int height;
    unsigned int entryCell;
    unsigned int exitCell;
    unsigned int* accessibleCells;
    size_t numAccessibleCells;
} Labyrinth;

Labyrinth* LABYRINTH_labyrinth(unsigned int width, unsigned int height, unsigned int entryCell, unsigned int exitCell);
Labyrinth* LABYRINTH_breakWall(Labyrinth* laby, unsigned int cell1, unsigned int cell2);
unsigned int LABYRINTH_width(const Labyrinth* laby);
unsigned int LABYRINTH_height(const Labyrinth* laby);
unsigned int LABYRINTH_entryCell(const Labyrinth* laby);
unsigned int LABYRINTH_exitCell(const Labyrinth* laby);
unsigned int* LABYRINTH_accessibleCells(const Labyrinth* laby, unsigned int cell, size_t* numAccessibleCells);
Labyrinth* LABYRINTH_generateLabyrinthe(
    unsigned int width,
    unsigned int height,
    unsigned int entryCell,
    unsigned int exitCell,
    Queue *connectionQueue);

#endif // LABYRINTH_H
