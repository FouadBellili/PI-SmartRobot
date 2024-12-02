#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "labyrinthe.h"
#include "connexions.h"


Labyrinthe* LABYRINTHE_generateLabyrinthe(
    unsigned int width, unsigned int height, 
    unsigned int entryBox, unsigned int exitBox,
    Connexion *queue, int queueSize) 
    {
    Labyrinthe laby =labyrinthe(unsigned int width, unsigned int height, unsigned int entryBox, unsigned int exitBox); // Initialisation du labyrinthe

    while (!estVide(queueSize)) {
        // Obtenir les connexions
        Connexion connexions = obtenirElement(queue, 0);

        // Récupérer case1 et case2
        int box1 = connexions.box1;
        int box2 = connexions.box2;

        // Supprimer le mur entre case1 et case2
        breakWall(box1, box2, &laby);

        // Défilement de la file (supprime la première connexion)
        for (int i = 0; i < queueSize - 1; i++) {
            queue[i] = queue[i + 1];
        }
        queueSize--;
    }

    return laby;
}
