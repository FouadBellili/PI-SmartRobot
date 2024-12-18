#!/bin/bash

# Nom du fichier exécutable
EXECUTABLE="bin/labyrinthe"

# Mesure du temps d'exécution
start_time=$(date +%s%N)

# Créez le dossier bin s'il n'existe pas
if [ ! -d "bin" ]; then
    echo "Création du dossier bin..."
    mkdir bin
fi
rm bin/labyrinthe
rm bin/robot
# Vérifiez si le fichier exécutable existe
if [ ! -f "$EXECUTABLE" ]; then
    rm bin/labyrinthe
    rm bin/robot
    echo "Compilation du programme..."
    gcc -o labyrinthe code/labyrinthe/src/pathFinder.c code/labyrinthe/src/queue.c code/labyrinthe/src/directionsToInstruction.c code/labyrinthe/src/parseFileToConnections.c code/labyrinthe/src/generateOrders.c code/labyrinthe/src/directionTarget.c code/labyrinthe/src/labyrinth.c code/labyrinthe/src/main.c -Icode/labyrinthe/include

    # Vérifiez si la compilation a réussi
    if [ $? -eq 0 ]; then
        echo "Compilation réussie."
        mv labyrinthe bin/
    else
        echo "Erreur lors de la compilation."
        exit 1
    fi

    gcc -o robot code/robot/src/motors.c code/robot/src/ultraSound.c code/robot/src/buzzer.c code/robot/src/LCD.c code/robot/src/lineFollower.c code/robot/src/robotController.c code/robot/src/main.c code/roboto/src/moveUntilIntersection.c -Icode/src/include -lwiringPi -lwiringPiDev

    if [ $? -eq 0 ]; then
        echo "Compilation réussie."
        mv robot bin/
    else
        echo "Erreur lors de la compilation."
        exit 1
    fi

else
    echo "Le fichier exécutable existe déjà."
fi

# Exécutez le programme
echo "Exécution du programme..."
./bin/labyrinthe 'labyrinth.txt' | sudo ./bin/robot

# Mesure du temps de fin
end_time=$(date +%s%N)

# Calcul du temps écoulé en millisecondes
elapsed_time=$(( (end_time - start_time) / 1000000 ))

echo "Temps d'exécution total : $elapsed_time millisecondes"
