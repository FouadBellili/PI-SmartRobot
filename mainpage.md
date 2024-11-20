@mainpage Documentation du Projet Robot

---

## Introduction

L’objectif de ce projet d’intégration est de concevoir un robot capable de sortir le plus rapidement possible d’un labyrinthe de forme « carré ». Pour ce faire, le robot suit une ligne tracée au sol pour se guider.
Au départ, le robot est toujours positionné face à la porte d’entrée du labyrinthe, parfaitement aligné sur la ligne de guidage.

---

## Participants

- [@pfougeray](https://gitlab.insa-rouen.fr/pfougeray)
- [@kelgueddari](https://gitlab.insa-rouen.fr/kelgueddari)
- [@rbonhomme](https://gitlab.insa-rouen.fr/rbonhomme)
- [@yguenegou](https://gitlab.insa-rouen.fr/yguenegou)
- [@fbellili](https://gitlab.insa-rouen.fr/fbellili)

---

## Fichiers Principaux

| Fichier            | Description                                                                 |
|--------------------|-----------------------------------------------------------------------------|
| **[moteurs.h](moteurs_8h.html)**       | Définitions et fonctions pour contrôler les moteurs.                      |
| **[ultraSound.h](ultraSound_8h.html)** | Définitions et fonctions pour utiliser le capteur à ultrasons.            |
| **[lineFollower.h](lineFollower_8h.html)** | Définitions et fonctions pour utiliser les suiveurs de ligne.              |

---

## Conventions de Nommage

### Variables
- Langue : Anglais
- Style : `camelCase`
- Exemple :
anAmazingVariable

### Fonctions
- Langue : Anglais
- Style : Commence par une minuscule, camelCase
- Préfixe : Nom du fichier d’origine
- Exemple : FILENAME_anAmazingFunction

### Types
- Langue : Anglais
- Style : Commence par une majuscule, camelCase
- Exemple : AnAmazingType

### Constantes
- Langue : Anglais
- Style : MAJUSCULES, séparées par des _
- Exemple : AN_AMAZING_CONSTANT
