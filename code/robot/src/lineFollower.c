#include <stdio.h>
#include <wiringPi.h>
#include "lineFollower.h"

void FOLLOWER_setup() {
    wiringPiSetup();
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
