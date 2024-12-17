#include <stdio.h>
#include <wiringPi.h>
#include "lineFollower.h"

void FOLLOWER_setup() {
    pinMode(FRONT_FOLLOWER, INPUT);
    pinMode(RIGHT_FOLLOWER, INPUT);
    pinMode(LEFT_FOLLOWER, INPUT);
}

int FOLLOWER_rightRead() {
    return digitalRead(RIGHT_FOLLOWER);
}
int FOLLOWER_leftRead() {
    return digitalRead(LEFT_FOLLOWER);
}

int FOLLOWER_frontRead() {
    int frontState = digitalRead(FRONT_FOLLOWER);
    return frontState;
}

void FOLLOWER_read_sensors(int *front, int *right, int *left) {
    *front = digitalRead(FRONT_FOLLOWER);
    *right = digitalRead(RIGHT_FOLLOWER);
    *left = digitalRead(LEFT_FOLLOWER);
}
