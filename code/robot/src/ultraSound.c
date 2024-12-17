#include <wiringPi.h>
#include <stdio.h>
#include <sys/time.h>
#include "ultraSound.h"  // Header file for ultrasonic sensor
#include "motors.h"  // Header file for motor control functions

// Initialize the ultrasonic sensor
void ULTRASOUND_init(void) {
    pinMode(ULTRA_ECHO, INPUT);
    pinMode(ULTRA_TRIG, OUTPUT);
}

// Measure distance using the ultrasonic sensor
float ULTRASOUND_disMeasure(void) {
    struct timeval tv1, tv2;
    long start, stop;
    float dis;

    // Generate a pulse to trigger the ultrasonic sensor
    digitalWrite(ULTRA_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(ULTRA_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(ULTRA_TRIG, LOW);

    // Wait for echo to go HIGH
    while (!(digitalRead(ULTRA_ECHO)));
    gettimeofday(&tv1, NULL);  // Record start time

    // Wait for echo to go LOW
    while (digitalRead(ULTRA_ECHO));
    gettimeofday(&tv2, NULL);  // Record end time

    // Calculate the duration of the echo pulse
    start = tv1.tv_sec * 1000000 + tv1.tv_usec;
    stop = tv2.tv_sec * 1000000 + tv2.tv_usec;

    // Calculate the distance (speed of sound = 34000 cm/s)
    dis = (float)(stop - start) / 1000000 * 34000 / 2;  // Divide by 2 to get the round-trip distance
    return dis;
}

int ULTRASOUND_checkThreshold() {
    int DIST_THRESHOLD=10;
    return ULTRASOUND_disMeasure() < DIST_THRESHOLD;
}
