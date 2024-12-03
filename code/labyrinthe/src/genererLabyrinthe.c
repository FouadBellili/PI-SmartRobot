#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "labyrinthe.h"
#include "connections.h"
#include "queue.h"

Labyrinthe* LABYRINTHE_generateLabyrinthe(
    unsigned int width, unsigned int height, 
    unsigned int entryBox, unsigned int exitBox,
    Connection *connectionQueue) 
    {
    int size = queueSize(connectionQueue)
    Labyrinthe* laby = LABYRINTHE_labyrinthe(width, height, entryBox, exitBox); // Initialisation du labyrinthe

    while (!isEmpty(size)) {
    
        // Obtenir les connexions
        
        Connection connections = obtenirElement(queue, 0);

        // Récupérer case1 et case2
        int box1 = connections.box1;
        int box2 = connections.box2;

        // Supprimer le mur entre case1 et case2
	LABYRINTHE_breakWall(box1, box2, laby);

        // Défilement de la file (supprime la première connexion)
        for (int i = 0; i < queueSize - 1; i++) {
            queue[i] = queue[i + 1];
        }
        queueSize--;
    }

    return laby;
}
