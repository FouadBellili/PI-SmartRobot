#include <stdio.h>
#include <wiringPi.h>
#include <unistd.h> // Pour la fonction usleep
#include "lineFollower.h"
#include "motors.h"

void moveUntilIntersection() {
    FOLLOWER_setup();
    setupMotors();

    while (1) {
        int lateralState = FOLLOWER_lateralRead();
        int frontState = FOLLOWER_frontRead();

        // Si le capteur frontal détecte une ligne ou si les deux capteurs latéraux détectent une ligne
        if (frontState == HIGH || lateralState == 3) {
            MOTORS_stopMotors();
            printf("Intersection détectée!\n");
            break;
        }

        MOTORS_moveForward();
        usleep(10000); // Ajuster le délai selon la vitesse du robot
    }
}
