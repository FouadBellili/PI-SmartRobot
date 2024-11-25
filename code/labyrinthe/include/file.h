#ifndef FILE_H
#define FILE_H

#include <stdbool.h>

#define MAX_ELEMENTS 50

typedef unsigned int NaturelNonNul;  ///< Type pour un naturel non nul (valeur positive)

/// Structure pour un élément de la liste chaînée
typedef struct Element {
    NaturelNonNul case;       ///< Valeur de l'élément (naturel non nul)
    struct Element* suivant;    ///< Pointeur vers l'élément suivant dans la liste chaînée
} Element;

/**
 * @brief Structure représentant une liste chaînée d'éléments.
 */
typedef struct Connexions {
    Element* lesConnexions;  ///< Pointeur vers le premier élément de la liste chaînée
    unsigned int nbConnexions; ///< Nombre d'éléments dans la liste
} Connexions;

/**
 * @brief Structure représentant une file.
 */
typedef struct File {
    Connexions* debut; ///< Liste chaînée du début de la file
    Connexions* fin;   ///< Liste chaînée de la fin de la file
} File;

/**
 * @brief Crée une nouvelle file vide.
 * 
 * @return Pointeur vers la structure File nouvellement créée.
 */
File* creerFile();

/**
 * @brief Vérifie si la file est vide.
 * 
 * @param file Pointeur vers la file.
 * @return true si la file est vide, sinon false.
 */
bool estVide(const File* file);

/**
 * @brief Ajoute un élément à la file.
 * 
 * @param file Pointeur vers la file.
 * @param valeur La valeur à ajouter à la file.
 */
void enfiler(File* file, NaturelNonNul valeur);

/**
 * @brief Retire et retourne l'élément en début de file.
 * 
 * @param file Pointeur vers la file.
 * @return La valeur de l'élément retiré.
 */
NaturelNonNul defiler(File* file);

/**
 * @brief Libère la mémoire utilisée par la file.
 * 
 * @param file Pointeur vers la file.
 */
void detruireFile(File* file);

/**
 * @brief Retourne la taille actuelle de la file.
 * 
 * @param file Pointeur vers la file.
 * @return La taille de la file.
 */
int tailleFile(const File* file);

#endif // FILE_H

