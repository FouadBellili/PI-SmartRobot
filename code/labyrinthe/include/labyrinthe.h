#ifndef Labyrinthe
#define Labyrinthe

#include <stddef.h>

typedef Liste_Chaine = *Case
typedef struct Case {
    unsigned int value;   // Naturel non nul
    Liste_Chaine Liste_Suivante;    // Pointeur vers le prochain élément
} Case;

#define TAILLE_TABLEAU 10   // Taille du tableau

typdef struct Labyrinthe {
	Case* tableauDeListes[TAILLE_TABLEAU];  // Tableau de pointeurs vers des listes
	unsigned int largeur;
	unsigned int hauteur;
	unsigned int caseDEntree;
	unsigned int caseDeSortie;
} Labyrinthe

#endif
