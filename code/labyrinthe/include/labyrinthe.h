#ifndef Labyrinthe
#define Labyrinthe

#include <stddef.h>

// Définition d'une structure pour représenter une case du labyrinthe (Liste Chainée)
typedef struct Case {
    unsigned int value;            // Naturel non nul représentant l'identifiant de la case
    struct Case* Liste_Suivante;   // Pointeur vers la prochaine case dans la liste chaînée
} Case;

// Définition de la structure principale du TAD Labyrinthe
typedef struct Labyrinthe {
    Case** tableauDeListes;        // Tableau de pointeurs vers des listes de cases accessibles
    unsigned int largeur;          // Largeur du labyrinthe (en nombre de cases)
    unsigned int hauteur;          // Hauteur du labyrinthe (en nombre de cases)
    unsigned int caseDEntree;      // Case d'entrée du labyrinthe
    unsigned int caseDeSortie;     // Case de sortie du labyrinthe
} Labyrinthe;

// Fonctions associées au TAD Labyrinthe
Labyrinthe* labyrinthe(unsigned int largeur, unsigned int hauteur, unsigned int entree, unsigned int sortie);
Labyrinthe* casserMur(Labyrinthe* labyrinthe, unsigned int c, unsigned int v);
unsigned int largeur(const Labyrinthe* labyrinthe);
unsigned int hauteur(const Labyrinthe* labyrinthe);
unsigned int caseDEntree(const Labyrinthe* labyrinthe);
unsigned int caseDeSortie(const Labyrinthe* labyrinthe);
Case* caseAccessibles(const Labyrinthe* labyrinthe, unsigned int c);

#endif
