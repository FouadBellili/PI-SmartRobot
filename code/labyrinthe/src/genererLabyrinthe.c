#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "labyrinthe.h"
#include "queue.h"

// Fonction pour obtenir un élément de la file
Connection obtenirElement(Queue *queue, int index) {
    if (index < 0 || (unsigned int)index >= queue->size) {
        fprintf(stderr, "Index hors limites\n");
        exit(EXIT_FAILURE);
    }
    Element* current = queue->front;
    for (int i = 0; i < index; i++) {
        current = current->nextElement;
    }
    return current->connection;
}

Labyrinthe* LABYRINTHE_generateLabyrinthe(unsigned int width, unsigned int height, unsigned int entryBox, unsigned int exitBox, Queue *connectionQueue) {
    unsigned int labyWidth = width, labyHeight = height, labyEntryBox = entryBox, labyExitBox = exitBox;
    Labyrinthe* laby = LABYRINTHE_labyrinthe(labyWidth, labyHeight, labyEntryBox, labyExitBox);

    if (laby == NULL) {
        fprintf(stderr, "Erreur lors de l'initialisation du labyrinthe\n");
        return NULL;
    }

    // Obtenir les connexions
    Connection connections = obtenirElement(connectionQueue, 0);

    // Récupérer case1 et case2
    int case1 = connections.box1;
    int case2 = connections.box2;

    // Supprimer le mur entre case1 et case2
    LABYRINTHE_breakWall(laby, case1, case2);

    // Défilement de la file (supprime la première connexion)
    QUEUE_dequeue(connectionQueue);

    // Répéter jusqu'à ce que la file soit vide
    while (!QUEUE_isEmpty(connectionQueue)) {
        connections = obtenirElement(connectionQueue, 0);
        case1 = connections.box1;
        case2 = connections.box2;
        LABYRINTHE_breakWall(laby, case1, case2);
        QUEUE_dequeue(connectionQueue);
    }

    return laby;
}
