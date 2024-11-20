@mainpage Documentation du Projet Robot

@section intro_sec Introduction

Ce projet permet de contrôler un robot équipé de moteurs et d'un capteur à ultrasons.
Vous trouverez ici la documentation complète du code source.

@section files_sec Fichiers principaux


- [moteurs.h](moteurs_8h.html) : Définitions et fonctions pour contrôler les moteurs.
- [ultraSound.h](ultraSound_8h.html) : Définitions et fonctions pour utiliser le capteur à ultrasons.
- [lineFollower.h](lineFollower_8h.html) : Définitions et fonction pour utilise les suiveurs de ligne

@section usage_sec Instructions

1. Initialisez les moteurs avec `initMoteurs()`.
2. Utilisez `avancer()`, `reculer()`, etc., pour contrôler le robot.
3. Mesurez la distance avec `ULTRASOUND_disMeasure()`.
