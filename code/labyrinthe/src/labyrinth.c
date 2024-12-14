#include "labyrinth.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

Labyrinth* LABYRINTH_labyrinth(unsigned int width, unsigned int height, unsigned int entryCell, unsigned int exitCell) {
    Labyrinth* laby = (Labyrinth*)malloc(sizeof(Labyrinth));
    if (!laby) {
        return NULL;
    }

    laby->width = width;
    laby->height = height;
    laby->entryCell = entryCell;
    laby->exitCell = exitCell;
    laby->accessibleCells = NULL;
    laby->numAccessibleCells = 0;

    return laby;
}

Labyrinth* LABYRINTH_breakWall(Labyrinth* laby, unsigned int cell1, unsigned int cell2) {
    if (!laby || cell1 == cell2) {
        return laby;
    }

    size_t newSize = laby->numAccessibleCells + 2;
    unsigned int* newCells = (unsigned int*)realloc(laby->accessibleCells, newSize * sizeof(unsigned int));
    if (!newCells) {
        return NULL;
    }

    laby->accessibleCells = newCells;
    laby->accessibleCells[laby->numAccessibleCells] = cell1;
    laby->accessibleCells[laby->numAccessibleCells + 1] = cell2;
    laby->numAccessibleCells = newSize;

    return laby;
}

unsigned int LABYRINTH_width(const Labyrinth* laby) {
    return laby ? laby->width : 0;
}

unsigned int LABYRINTH_height(const Labyrinth* laby) {
    return laby ? laby->height : 0;
}

unsigned int LABYRINTH_entryCell(const Labyrinth* laby) {
    return laby ? laby->entryCell : 0;
}

unsigned int LABYRINTH_exitCell(const Labyrinth* laby) {
    return laby ? laby->exitCell : 0;
}

unsigned int* LABYRINTH_accessibleCells(const Labyrinth* laby, size_t* numAccessibleCells) {
    if (numAccessibleCells) {
        *numAccessibleCells = laby ? laby->numAccessibleCells : 0;
    }
    return laby ? laby->accessibleCells : NULL;
}

Labyrinth* LABYRINTH_generateLabyrinthe(
    unsigned int width,
    unsigned int height,
    unsigned int entryCell,
    unsigned int exitCell,
    Queue* connectionQueue
) {
    // Crée le labyrinthe
    Labyrinth* laby = LABYRINTH_labyrinth(width, height, entryCell, exitCell);
    if (!laby) {
        return NULL;
    }

    // Traite les connexions dans la file
    while (!QUEUE_isEmpty(connectionQueue)) {
        // Défile une connexion en tant que void* et la cast en Connection*
        Connection* conn = (Connection*)QUEUE_dequeue(connectionQueue);

        // Vérifie que la connexion est valide
        if (conn) {
            // Supprime le mur entre les deux cellules
            LABYRINTH_breakWall(laby, conn->cell1, conn->cell2);

            // Libère la mémoire allouée pour la connexion
            free(conn);
        }
    }

    return laby;
}

