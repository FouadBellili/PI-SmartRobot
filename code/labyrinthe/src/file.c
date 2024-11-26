#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "file.h"

/**
 * @brief Crée une nouvelle file vide.
 *
 * @return Pointeur vers la structure FileConnexions nouvellement créée.
 */
FileConnexions* creerFile() {
    FileConnexions* file = (FileConnexions*)malloc(sizeof(FileConnexions));
    if (!file) {
        printf("Erreur d'allocation mémoire pour la file.\n");
        exit(1); // Arrêter en cas d'échec d'allocation
    }
    (*file).premier = NULL;
    (*file).dernier = NULL;
    (*file).taille = 0;
    return file;
}

/**
 * @brief Vérifie si la file est vide.
 *
 * @param file Pointeur vers la file.
 * @return true si la file est vide, sinon false.
 */
bool estVide(const FileConnexions* file) {
    return (*file).taille == 0;
}

/**
 * @brief Ajoute un élément à la file.
 *
 * @param file Pointeur vers la file.
 * @param element L'élément à ajouter à la file.
 */
void enfiler(FileConnexions* file, Element element) {
    // Créer un nouvel élément pour la connexion
    Element* nouvelElement = (Element*)malloc(sizeof(Element));
    if (!nouvelElement) {
        printf("Erreur d'allocation mémoire pour un nouvel élément.\n");
        exit(1);
    }
    (*nouvelElement).connexion = element.connexion;
    (*nouvelElement).caseSuivante = NULL;

    // Ajouter le nouvel élément à la fin de la file
    if (estVide(file)) {
        (*file).premier = nouvelElement;
        (*file).dernier = nouvelElement;
    } else {
        (*(*file).dernier).caseSuivante = nouvelElement;
        (*file).dernier = nouvelElement;
    }

    (*file).taille++;
}

/**
 * @brief Retire et retourne l'élément en début de file.
 *
 * @param file Pointeur vers la file.
 * @return L'élément retiré.
 */
Element defiler(FileConnexions* file) {
    if (estVide(file)) {
        printf("La file est vide. Impossible de défiler.\n");
        exit(1); // Arrêter en cas d'erreur
    }

    Element* elementRetire = (*file).premier;
    Element element = *elementRetire;

    (*file).premier = (*elementRetire).caseSuivante;
    if ((*file).premier == NULL) {
        (*file).dernier = NULL; // Si la file est vide après defiler
    }

    free(elementRetire);
    (*file).taille--;
    return element;
}

/**
 * @brief Libère la mémoire utilisée par la file.
 *
 * @param file Pointeur vers la file.
 */
void detruireFile(FileConnexions* file) {
    while (!estVide(file)) {
        defiler(file); // Défile tous les éléments
    }
    free(file); // Libérer la structure de la file elle-même
}

/**
 * @brief Retourne la taille actuelle de la file.
 *
 * @param file Pointeur vers la file.
 * @return La taille de la file.
 */
int tailleFile(const FileConnexions* file) {
    return (*file).taille;
}

/**
 * @brief Ajoute une connexion à la file.
 *
 * @param file Pointeur vers la file.
 * @param case1 Première case de la connexion.
 * @param case2 Deuxième case de la connexion.
 */
void creerConnexion(Connexion connexion, NaturelNonNul case1, NaturelNonNul case2) {
    Connexion connexion = {case1, case2};
}

