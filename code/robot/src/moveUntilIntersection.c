#include <stdio.h>
#include <wiringPi.h>
#include <unistd.h> // Pour la fonction usleep
#include <pthread.h>
#include "lineFollower.h"
#include "motors.h"
#include "ultraSound.h"
#include "buzzer.h"
#include "moveUntilIntersection.h"

volatile int intersectionDetected = 0;

void* moveRobot(void* arg) {
    while (!intersectionDetected) {
        int rightState = FOLLOWER_rightRead();
        int frontState = FOLLOWER_frontRead();
        int leftState = FOLLOWER_leftRead();

        float distance = ULTRASOUND_disMeasure();
        int DIST_THRESHOLD = 10;
        if (distance <= DIST_THRESHOLD) {
            MOTORS_stopMotors();
            playTone(126, 500);
        } else {
            MOTORS_adjust_direction(frontState, rightState, leftState);
        }

        usleep(100000); // Ajuster le délai selon la vitesse du robot
    }
    return NULL;
}

void* readSensors(void* arg) {
    while (!intersectionDetected) {
        int front, right, left;
        FOLLOWER_read_sensors(&front, &right, &left);
        usleep(100000); // Ajuster le délai selon la vitesse du robot
    }
    return NULL;
}

void* detectIntersection(void* arg) {
    while (!intersectionDetected) {
        int frontState = FOLLOWER_frontRead();
        int leftState = FOLLOWER_leftRead();
        int rightState = FOLLOWER_rightRead();

        if (frontState == 1 && (leftState == 1 || rightState == 1)) {
            printf("Intersection détectée!\n");
            MOTORS_moveForward(400);
            delay(750);
            printf("Stop!\n");
            MOTORS_stopMotors();
            delay(400);
            intersectionDetected = 1; // Set the flag to indicate intersection detected
            break;
        }

        usleep(100000); // Ajuster le délai selon la vitesse du robot
    }
    return NULL;
}



void moveUntilIntersection() {
    FOLLOWER_setup();
    MOTORS_initMotors();

    pthread_t moveThread, sensorThread, intersectionThread;

    // Réinitialiser la variable de contrôle
    intersectionDetected = 0;

    // Créer les threads
    pthread_create(&moveThread, NULL, moveRobot, NULL);
    pthread_create(&sensorThread, NULL, readSensors, NULL);
    pthread_create(&intersectionThread, NULL, detectIntersection, NULL);

    // Attendre que les threads se terminent
    pthread_join(moveThread, NULL);
    pthread_join(sensorThread, NULL);
    pthread_join(intersectionThread, NULL);
}
