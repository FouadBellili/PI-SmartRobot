#include <stdlib.h>
#include <stdio.h>
#include "labyrinthe.h"

Labyrinthe genererLabyrinthe(int largeur, int hauteur, int entree, int sortie, Connexion *file, int tailleFile) {
    Labyrinthe laby = labyrinthe(largeur, hauteur, entree, sortie); // Initialisation du labyrinthe

    while (!estVide(tailleFile)) {
        // Obtenir les connexions
        Connexion connexions = obtenirElement(file, 0);

        // Récupérer case1 et case2
        int case1 = connexions.case1;
        int case2 = connexions.case2;

        // Supprimer le mur entre case1 et case2
        casserMur(case1, case2, &laby);

        // Défilement de la file (supprime la première connexion)
        for (int i = 0; i < tailleFile - 1; i++) {
            file[i] = file[i + 1];
        }
        tailleFile--;
    }

    return laby;
}
