#ifndef Connections
#define Connections

#include <stddef.h>



// Définition d'une connexion entre deux cases du labyrinthe
typedef struct {
    unsigned int case1; // Première case de la connexion
    unsigned int case2; // Seconde case de la connexion
} Connection;

