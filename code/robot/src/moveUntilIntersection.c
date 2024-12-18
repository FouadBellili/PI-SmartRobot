#include <stdio.h>
#include <wiringPi.h>
#include <unistd.h> // Pour la fonction usleep
#include "lineFollower.h"
#include "motors.h"
#include "ultraSound.h"
#include "buzzer.h"
#include "moveUntilIntersection.h"

void stabiliser() {
    while (1) {
        int rightState = FOLLOWER_rightRead();
        int frontState = FOLLOWER_frontRead();
        int leftState = FOLLOWER_leftRead();

        // Ajuster la direction en fonction des capteurs de ligne
        MOTORS_adjust_direction(frontState, rightState, leftState);
        // Si le capteur frontal détecte une ligne ou si les deux capteurs latéraux détectent une ligne
        if (frontState == 1 || (leftState == 1 && rightState == 1)) {
            MOTORS_stopMotors();
            printf("Robot stabilisé sur la ligne.\n");
            break;
        }


    }
}

void moveUntilIntersection() {
    FOLLOWER_setup();
    MOTORS_initMotors();

    while (1) {
        int rightState = FOLLOWER_rightRead();
        int frontState = FOLLOWER_frontRead();
	int leftState = FOLLOWER_leftRead();
        // Si le capteur frontal détecte une ligne ou si les deux capteurs latéraux détectent une ligne
        float distance = ULTRASOUND_disMeasure();
        int DIST_THRESHOLD = 10;
        if (distance <= DIST_THRESHOLD) {
                MOTORS_stopMotors();
                playTone(126,500);
          }
        MOTORS_adjust_direction(frontState, rightState, leftState);
        delay(100);
        if (frontState == 1 && (leftState == 1 && rightState == 1)) {
            printf("Intersection détectée!\n");
            stabiliser();
            MOTORS_moveForward(400);
            delay(5000);
            MOTORS_stopMotors();
            break;
        }

        usleep(100000); // Ajuster le délai selon la vitesse du robot
    }
}
