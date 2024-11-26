#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include <stddef.h> // Pour size_t

// Définition de la structure Labyrinthe
typedef struct {
    unsigned int width;          // Largeur du labyrinthe
    unsigned int height;         // Hauteur du labyrinthe
    unsigned int entryBox;       // Case d'entrée
    unsigned int exitBox;        // Case de sortie
    unsigned int* accessibleCases; // Tableau des cases accessibles
    size_t nbAccessibleCases;    // Nombre de cases accessibles
} Labyrinthe;

// Prototypes des fonctions
Labyrinthe* labyrinthe(unsigned int width, unsigned int height, unsigned int entryBox, unsigned int exitBox);
Labyrinthe* breakWall(Labyrinthe* laby, unsigned int box1, unsigned int box2);
unsigned int width(const Labyrinthe* laby);
unsigned int height(const Labyrinthe* laby);
unsigned int entryBox(const Labyrinthe* laby);
unsigned int exitBox(const Labyrinthe* laby);
unsigned int* accessibleCases(const Labyrinthe* laby, size_t* nbCases);

#endif // LABYRINTHE_H

