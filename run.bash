#!/bin/bash

# Vérifiez si un argument a été passé
if [ $# -eq 0 ]; then
    echo "Usage: $0 <labyrinth_file>"
    exit 1
fi

# Nom du fichier exécutable
EXECUTABLE="bin/labyrinthe"

# Mesure du temps d'exécution
start_time=$(date +%s%N)

# Créez le dossier bin s'il n'existe pas
if [ ! -d "bin" ]; then
    echo "Création du dossier bin..."
    mkdir bin
fi

# Supprimez les anciens fichiers exécutables s'ils existent
rm -f bin/labyrinthe bin/robot

# Compilation du programme labyrinthe
echo "Compilation du programme labyrinthe..."
make labyrinthe

# Vérifiez si la compilation a réussi
if [ $? -ne 0 ]; then
    echo "Erreur lors de la compilation de labyrinthe."
    exit 1
fi

# Compilation du programme robot
echo "Compilation du programme robot..."
make robot

# Vérifiez si la compilation a réussi
if [ $? -ne 0 ]; then
    echo "Erreur lors de la compilation de robot."
    exit 1
fi

# Exécutez le programme avec l'argument passé
echo "Exécution du programme avec le fichier $1..."
./bin/labyrinthe "$1" | sudo ./bin/robot

# Mesure du temps de fin
end_time=$(date +%s%N)

# Calcul du temps écoulé en millisecondes
elapsed_time=$(( (end_time - start_time) / 1000000 ))

echo "Temps d'exécution total : $elapsed_time millisecondes"
