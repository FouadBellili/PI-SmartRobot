#include <stdio.h>
#include <wiringPi.h>
#include <unistd.h> // Pour la fonction usleep
#include "lineFollower.h"
#include "motors.h"
#include "ultraSound.h"
#include "buzzer.h"
#include "moveUntilIntersection.h"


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
        else {
        MOTORS_adjust_direction(frontState, rightState, leftState);
        if (frontState == 1 && (leftState == 1 || rightState == 1)) {
            printf("Intersection détectée!\n");
            MOTORS_moveForward(500);
            delay(650);
            printf("Stop!\n");
            MOTORS_stopMotors();
            delay(200);
            break;}
        }

        usleep(100000); // Ajuster le délai selon la vitesse du robot
    }
}
