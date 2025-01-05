#ifndef PATHFINDER_H
#define PATHFINDER_H

#include <stdio.h>
#include "tuple.h"
#include "costMin.h"
#include "reconstruct.h"
#include "heuristicFunction.h"
#include "queue.h"
#include "labyrinth.h"
#include "isPresent.h"

/**
 * @file pathfinder.h
 * @brief Interface pour la recherche de chemins dans un labyrinthe.
 *
 * Ce fichier fournit des fonctions pour implémenter un algorithme de recherche de chemin,
 * telles que l'initialisation des structures de données, l'exploration du labyrinthe, et
 * la reconstruction du chemin optimal entre une cellule de départ et une cellule d'arrivée.
 */

/**
 * @brief Initialise un tableau de prédécesseurs pour un certain nombre de cellules.
 *
 * Ce tableau sera utilisé pour stocker, pour chaque cellule, l'indice de sa cellule prédécesseur,
 * ce qui permet de reconstruire le chemin une fois la recherche terminée.
 *
 * @param numCells Le nombre total de cellules dans le labyrinthe.
 * @return Un pointeur vers le tableau de prédécesseurs initialisé.
 */
int* initializePredecessorArray(size_t numCells);

/**
 * @brief Crée et initialise une queue pour l'algorithme de recherche de chemin.
 *
 * Cette fonction crée une queue utilisée pour l'exploration des cellules dans l'algorithme de recherche.
 * La cellule de départ est ajoutée à la queue.
 *
 * @param start L'indice de la cellule de départ.
 * @return Un pointeur vers la queue initialisée.
 */
Queue* createAndInitializeOpenQueue(unsigned int start);

/**
 * @brief Explore le labyrinthe à partir de la cellule de départ.
 *
 * Cette fonction effectue l'exploration du labyrinthe en utilisant une queue d'ouverture
 * (Open Queue). Elle explore les cellules voisines et met à jour le tableau des prédécesseurs
 * en fonction du meilleur chemin trouvé jusqu'à chaque cellule.
 *
 * @param laby Un pointeur vers l'objet `Labyrinth` à explorer.
 * @param openQueue La queue contenant les cellules à explorer.
 * @param predecessor Le tableau des prédécesseurs des cellules.
 * @param start L'indice de la cellule de départ.
 * @param end L'indice de la cellule d'arrivée.
 * @return Un pointeur vers la queue mise à jour après exploration.
 */
Queue* exploreLabyrinth(Labyrinth* laby, Queue* openQueue, int* predecessor, unsigned int start, unsigned int end);

/**
 * @brief Traite les voisins d'une cellule lors de l'exploration.
 *
 * Cette fonction explore les cellules voisines d'une cellule donnée et met à jour les informations
 * nécessaires pour l'algorithme de recherche de chemin, comme l'ajout des voisins dans la queue.
 *
 * @param laby Un pointeur vers l'objet `Labyrinth` à explorer.
 * @param openQueue La queue contenant les cellules à explorer.
 * @param predecessor Le tableau des prédécesseurs des cellules.
 * @param currentCell L'indice de la cellule actuellement explorée.
 */
void processNeighbors(Labyrinth* laby, Queue* openQueue, int* predecessor, unsigned int currentCell);

/**
 * @brief Reconstruit le chemin optimal en remontant les prédécesseurs.
 *
 * Une fois la recherche terminée, cette fonction reconstruit le chemin optimal du départ
 * à l'arrivée en suivant les indices des cellules prédécesseurs.
 *
 * @param predecessor Le tableau des prédécesseurs des cellules.
 * @param start L'indice de la cellule de départ.
 * @param end L'indice de la cellule d'arrivée.
 * @return Un pointeur vers la queue contenant les cellules du chemin reconstruit.
 */
Queue* reconstructPath(int* predecessor, unsigned int start, unsigned int end);

/**
 * @brief Fonction principale pour trouver le chemin dans le labyrinthe.
 *
 * Cette fonction initie l'algorithme de recherche de chemin dans le labyrinthe. Elle crée les
 * structures nécessaires, appelle les fonctions d'exploration et de reconstruction de chemin,
 * et retourne le chemin trouvé sous forme de queue.
 *
 * @param laby Un pointeur vers l'objet `Labyrinth` dans lequel rechercher le chemin.
 * @return Un pointeur vers la queue contenant les cellules du chemin trouvé.
 */
Queue* pathFinder(Labyrinth* laby);

#endif // PATHFINDER_H
