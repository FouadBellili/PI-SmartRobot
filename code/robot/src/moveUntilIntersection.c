#include <stdio.h>
#include <wiringPi.h>
#include <unistd.h> // Pour la fonction usleep
#include "lineFollower.h"
#include "motors.h"
#include "ultraSound.h"
#include "buzzer.h"
#include "moveUntilIntersection.h"

// Define constants
#define DIST_THRESHOLD 10
#define DELAY_TIME 800

void moveUntilIntersection() {
    FOLLOWER_setup();
    MOTORS_initMotors();
    int rightState;
    int frontState;
    int leftState;
    while (1) {
        FOLLOWER_read_sensors(&frontState, &rightState, &leftState);
        // Measure distance using ultrasound sensor
        float distance = ULTRASOUND_disMeasure();

        // Check for obstacle
        if (distance <= DIST_THRESHOLD) {
            MOTORS_stopMotors();
            playTone(126, 500);
            printf("Obstacle détecté!\n");
            break;
        }

        // Check for intersection
        // if (frontState == 1 && (leftState == 1 || rightState == 1)) {
        //     MOTORS_stopMotors();
        //     printf("Intersection détectée!\n");
        //     break;
        // } else {
            MOTORS_adjust_direction(frontState, rightState, leftState);
        // }
    }
}
