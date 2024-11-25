#ifndef FILE_H
#define FILE_H

#include <stdbool.h>

typedef unsigned int NaturelNonNul;  ///< Type pour un naturel non nul (valeur positive)

/**
 * @brief Structure représentant une seule connexion entre 2 cases du Labyrinthe.
 */

typedef struct Connexion {
    NaturelNonNul case1; ///< Première case de la connexion
    NaturelNonNul case2; ///< Deuxième case de la connexion
} Connexion;

/**
 * @brief Structure représentant une liste chaînée d'éléments (de connexions).
 */

typedef struct Element {
    Connexion connexion;           ///< La connexion entre deux cases
    struct Element* caseSuivante;  ///< Pointeur vers l’élément suivant
} Element;

/**
 * @brief Structure représentant une file de connexions.
 */

typedef struct FileConnexions {
    Element* premier; ///< Pointeur vers le premier élément de la liste
    Element* dernier; ///< Pointeur vers le dernier élément de la liste (facilite l’ajout)
    unsigned int taille; ///< Nombre de connexions dans cette liste
} FileConnexions;

/**
 * @brief Crée une nouvelle file vide.
 * 
 * @return Pointeur vers la structure File nouvellement créée.
 */
FileConnexions* creerFile();

/**
 * @brief Vérifie si la file est vide.
 * 
 * @param file Pointeur vers la file.
 * @return true si la file est vide, sinon false.
 */
bool estVide(const FileConnexions* file);

/**
 * @brief Ajoute un élément à la file.
 * 
 * @param file Pointeur vers la file.
 * @param valeur La valeur à ajouter à la file.
 */
void enfiler(FileConnexions* file, Element element);

/**
 * @brief Retire et retourne l'élément en début de file.
 * 
 * @param file Pointeur vers la file.
 * @return La valeur de l'élément retiré.
 */
Element defiler(FileConnexions* file);

/**
 * @brief Libère la mémoire utilisée par la file.
 * 
 * @param file Pointeur vers la file.
 */
void detruireFile(FileConnexions* file);

/**
 * @brief Retourne la taille actuelle de la file.
 * 
 * @param file Pointeur vers la file.
 * @return La taille de la file.
 */
int tailleFile(const FileConnexions* file);

/**
 * @brief Ajoute une connexion à la file. 
 *
 * @param file Pointeur vers la file. 
 * @param case1 Première case de la connexion. 
 * @param case2 Deuxième case de la connexion. 
 */ 
 void ajouterConnexion(Connexion connexion, NaturelNonNul case1, NaturelNonNul case2);
 
 /**
 * @brief Supprime la première connexion correspondant à case1 et case2. 
 * 
 * @param file Pointeur vers la file. 
 */ 
 void supprimerConnexion(Connexion connexion);


#endif // FILE_H

