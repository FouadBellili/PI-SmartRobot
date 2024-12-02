#ifndef CONNEXIONS_H
#define CONNEXIONS_H

#include <stddef.h>  // Pour size_t
#include "labyrinthe.h" // Inclure pour utiliser la structure Labyrinthe si nécessaire

// Définition de la structure Connexion
typedef struct {
    unsigned int box1; // Première case de la connexion
    unsigned int box2; // Seconde case de la connexion
} Connexion;


Labyrinthe* LABYRINTHE_generateLabyrinthe(
    unsigned int width,
    unsigned int height,
    unsigned int entryBox,
    unsigned int exitBox,
    Connexion* queue,
    int queueSize);


#endif
