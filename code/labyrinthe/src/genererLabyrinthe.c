#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "labyrinthe.h"
#include "connexions.h"


Labyrinthe LABYRINTHE_generateLabyrinthe(int width, int height, int entryBox, int exitBox, Connexion *file, int fileSize) {
    Labyrinthe laby = labyrinthe(width, height, entryBox, exitBox); // Initialisation du labyrinthe

    while (!estVide(tailleFile)) {
        // Obtenir les connexions
        Connexions connexions = obtenirElement(file, 0);

        // Récupérer case1 et case2
        int box1 = connexions.case1;
        int box2 = connexions.case2;

        // Supprimer le mur entre case1 et case2
        breakWall(box1, box2, &laby);

        // Défilement de la file (supprime la première connexion)
        for (int i = 0; i < fileSize - 1; i++) {
            file[i] = file[i + 1];
        }
        sizeFile--;
    }

    return laby;
}
