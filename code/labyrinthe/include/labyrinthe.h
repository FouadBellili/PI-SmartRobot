#ifndef LABYRINTHE_H
#define LABYRINTHE_H
#include "connections.h"
#include "queue.h"
#include <stddef.h>

typedef struct {
    unsigned int width;
    unsigned int height;
    unsigned int entryBox;
    unsigned int exitBox;
    unsigned int* accessibleCases;
    size_t nbAccessibleCases;
} Labyrinthe;

Labyrinthe* LABYRINTHE_labyrinthe(unsigned int width, unsigned int height, unsigned int entryBox, unsigned int exitBox);
Labyrinthe* LABYRINTHE_breakWall(Labyrinthe* laby, unsigned int box1, unsigned int box2);
unsigned int LABYRINTHE_width(const Labyrinthe* laby);
unsigned int LABYRINTHE_height(const Labyrinthe* laby);
unsigned int LABYRINTHE_entryBox(const Labyrinthe* laby);
unsigned int LABYRINTHE_exitBox(const Labyrinthe* laby);
unsigned int* LABYRINTHE_accessibleCases(const Labyrinthe* laby, size_t* nbCases);
Labyrinthe* LABYRINTHE_generateLabyrinthe(
    unsigned int width,
    unsigned int height,
    unsigned int entryBox,
    unsigned int exitBox,
    Queue *connectionQueue);

#endif // LABYRINTHE_H
