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
gcc -o bin/labyrinthe \
    code/labyrinthe/src/pathFinder.c \
    code/labyrinthe/src/queue.c \
    code/labyrinthe/src/directionsToInstruction.c \
    code/labyrinthe/src/parseFileToConnections.c \
    code/labyrinthe/src/generateOrders.c \
    code/labyrinthe/src/directionTarget.c \
    code/labyrinthe/src/labyrinth.c \
    code/labyrinthe/src/main.c \
    -Icode/labyrinthe/include

# Vérifiez si la compilation a réussi
if [ $? -ne 0 ]; then
    echo "Erreur lors de la compilation de labyrinthe."
    exit 1
fi

# Compilation du programme robot
echo "Compilation du programme robot..."
gcc -o bin/robot \
    code/robot/src/motors.c \
    code/robot/src/ultraSound.c \
    code/robot/src/buzzer.c \
    code/robot/src/LCD.c \
    code/robot/src/lineFollower.c \
    code/robot/src/robotController.c \
    code/robot/src/main.c \
    code/robot/src/moveUntilIntersection.c \
    -Icode/robot/include \
    -lwiringPi -lwiringPiDev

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
