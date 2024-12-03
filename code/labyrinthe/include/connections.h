#ifndef CONNECTIONS_H
#define CONNECTIONS_H

#include <stddef.h>  // Pour size_t
#include "labyrinthe.h" // Inclure pour utiliser la structure Labyrinthe si nécessaire
#include "queue.h"

// Définition de la structure Connexion
typedef struct {
    unsigned int box1; // Première case de la connexion
    unsigned int box2; // Seconde case de la connexion
} Connection;


Labyrinthe* LABYRINTHE_generateLabyrinthe(
    unsigned int width,
    unsigned int height,
    unsigned int entryBox,
    unsigned int exitBox,
    Queue *connectionQueue);


#endif
