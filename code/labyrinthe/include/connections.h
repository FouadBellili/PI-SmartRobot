#ifndef CONNECTIONS_H
#define CONNECTIONS_H

#include <stddef.h>  // Pour size_t
#include <stdlib.h>
#include "labyrinth.h" // Inclure pour utiliser la structure Labyrinthe si nécessaire
// Définition de la structure Connexion
typedef struct {
    unsigned int box1; // Première case de la connexion
    unsigned int box2; // Seconde case de la connexion
} Connection;


#endif
