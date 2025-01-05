#ifndef LABYRINTH_H
#define LABYRINTH_H
#include "connections.h"
#include "queue.h"
#include <stddef.h>

/**
 * @file labyrinth.h
 * @brief Interface pour gérer un labyrinthe.
 *
 * Ce fichier fournit des fonctions pour créer, manipuler et obtenir des informations
 * sur un labyrinthe, telles que la taille, les cellules accessibles et la génération du labyrinthe.
 */

/**
 * @brief Structure représentant un labyrinthe.
 *
 * Cette structure contient les informations essentielles sur un labyrinthe, y compris ses dimensions,
 * les cellules accessibles, ainsi que l'entrée et la sortie.
 */
typedef struct {
    unsigned int width;               /**< Largeur du labyrinthe. */
    unsigned int height;              /**< Hauteur du labyrinthe. */
    unsigned int entryCell;           /**< Cellule d'entrée du labyrinthe. */
    unsigned int exitCell;            /**< Cellule de sortie du labyrinthe. */
    unsigned int* accessibleCells;    /**< Tableau des cellules accessibles. */
    size_t numAccessibleCells;        /**< Nombre de cellules accessibles. */
} Labyrinth;

/**
 * @brief Crée un nouveau labyrinthe avec les dimensions et cellules d'entrée et de sortie spécifiées.
 *
 * Cette fonction alloue de la mémoire pour un nouveau labyrinthe, initialise ses dimensions,
 * et définit les cellules d'entrée et de sortie.
 *
 * @param width La largeur du labyrinthe.
 * @param height La hauteur du labyrinthe.
 * @param entryCell L'index de la cellule d'entrée.
 * @param exitCell L'index de la cellule de sortie.
 * @return Un pointeur vers le labyrinthe créé.
 */
Labyrinth* LABYRINTH_labyrinth(unsigned int width, unsigned int height, unsigned int entryCell, unsigned int exitCell);

/**
 * @brief Ajoute une connexion (ou brise un mur) entre deux cellules du labyrinthe.
 *
 * Cette fonction modifie la structure du labyrinthe en brisant un mur entre deux cellules spécifiées.
 *
 * @param laby Un pointeur vers l'objet `Labyrinth` à modifier.
 * @param cell1 L'index de la première cellule.
 * @param cell2 L'index de la seconde cellule.
 * @return Un pointeur vers le labyrinthe modifié.
 */
Labyrinth* LABYRINTH_breakWall(Labyrinth* laby, unsigned int cell1, unsigned int cell2);

/**
 * @brief Récupère la largeur du labyrinthe.
 *
 * Cette fonction renvoie la largeur du labyrinthe.
 *
 * @param laby Un pointeur vers l'objet `Labyrinth`.
 * @return La largeur du labyrinthe.
 */
unsigned int LABYRINTH_width(const Labyrinth* laby);

/**
 * @brief Récupère la hauteur du labyrinthe.
 *
 * Cette fonction renvoie la hauteur du labyrinthe.
 *
 * @param laby Un pointeur vers l'objet `Labyrinth`.
 * @return La hauteur du labyrinthe.
 */
unsigned int LABYRINTH_height(const Labyrinth* laby);

/**
 * @brief Récupère la cellule d'entrée du labyrinthe.
 *
 * Cette fonction renvoie l'index de la cellule d'entrée du labyrinthe.
 *
 * @param laby Un pointeur vers l'objet `Labyrinth`.
 * @return L'index de la cellule d'entrée.
 */
unsigned int LABYRINTH_entryCell(const Labyrinth* laby);

/**
 * @brief Récupère la cellule de sortie du labyrinthe.
 *
 * Cette fonction renvoie l'index de la cellule de sortie du labyrinthe.
 *
 * @param laby Un pointeur vers l'objet `Labyrinth`.
 * @return L'index de la cellule de sortie.
 */
unsigned int LABYRINTH_exitCell(const Labyrinth* laby);

/**
 * @brief Récupère les cellules accessibles depuis une cellule donnée.
 *
 * Cette fonction renvoie un tableau contenant les cellules accessibles depuis une cellule donnée,
 * ainsi que leur nombre.
 *
 * @param laby Un pointeur vers l'objet `Labyrinth`.
 * @param cell L'index de la cellule à partir de laquelle on recherche les cellules accessibles.
 * @param numAccessibleCells Un pointeur vers une variable qui sera remplie avec le nombre de cellules accessibles.
 * @return Un tableau contenant les indices des cellules accessibles depuis la cellule spécifiée.
 */
unsigned int* LABYRINTH_accessibleCells(const Labyrinth* laby, unsigned int cell, size_t* numAccessibleCells);

/**
 * @brief Génère un labyrinthe en utilisant une queue de connexions.
 *
 * Cette fonction crée un labyrinthe en générant les connexions entre les cellules via une queue
 * d'éléments représentant les connexions entre les cellules.
 *
 * @param width La largeur du labyrinthe.
 * @param height La hauteur du labyrinthe.
 * @param entryCell L'index de la cellule d'entrée.
 * @param exitCell L'index de la cellule de sortie.
 * @param connectionQueue Un pointeur vers une queue qui contiendra les connexions entre les cellules.
 * @return Un pointeur vers le labyrinthe généré.
 */
Labyrinth* LABYRINTH_generateLabyrinthe(
    unsigned int width,
    unsigned int height,
    unsigned int entryCell,
    unsigned int exitCell,
    Queue *connectionQueue);

#endif // LABYRINTH_H
