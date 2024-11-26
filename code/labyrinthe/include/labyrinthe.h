#ifndef Labyrinthe
#define Labyrinthe

#include <stddef.h>


// Définition du labyrinthe
typedef struct {
    unsigned int largeur;          // Largeur du labyrinthe
    unsigned int hauteur;          // Hauteur du labyrinthe
    unsigned int caseDEntree;           // Case d'entrée dans le labyrinthe
    unsigned int caseDeSortie;           // Case de sortie du labyrinthe
    size_t nbConnexions;           // Nombre de connexions
    unsigned int* casesAccessibles; // Liste des cases accessibles à partir des connexions
    size_t nbCasesAccessibles;     // Nombre de cases accessibles
} Labyrinthe;

// Prototypes des fonctions
Labyrinthe* labyrinthe(unsigned int largeur, unsigned int hauteur, unsigned int caseDEntree, unsigned int caseDeSortie);
Labyrinthe* casserMur(Labyrinthe* laby, unsigned int case1, unsigned int case2);
unsigned int largeur(const Labyrinthe* laby);
unsigned int hauteur(const Labyrinthe* laby);
unsigned int caseDEntree(const Labyrinthe* laby);
unsigned int caseDeSortie(const Labyrinthe* laby);
unsigned int* caseAccessibles(const Labyrinthe* laby, size_t* nbCases); // Renvoie un tableau des cases accessibles

#endif // Labyrinthe

