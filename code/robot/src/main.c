#include <wiringPi.h>
#include <stdio.h>
#include "moteurs.h"  // Include motor control functions
#include "ultraSound.h"  // Include ultrasonic sensor functions

#define DIST_THRESHOLD 30  // Distance threshold for stopping motors

// Main loop to control the robot based on the ultrasonic sensor distance
void robotControlLoop() {
    wiringPiSetupGpio();  // Initialize WiringPi library
    ULTRASOUND_init();  // Initialize ultrasonic sensor
    initMotors();  // Initialize motors

    while (1) {
        // Measure the distance
        float distance = ULTRASOUND_disMeasure();
        printf("Distance: %.2f cm\n", distance);  // Print the current distance

        // Move forward as long as no obstacle is detected (distance > threshold)
        if (distance > DIST_THRESHOLD) {
            avancer(500);  // Move forward at 50% speed
        } else {
            // Stop if an obstacle is detected (distance <= threshold)
            printf("Obstacle detected, stopping motors...\n");
            arreter();  // Stop motors
        }

        delay(500);  // Small delay to avoid excessive CPU usage
    }
}

int main() {
    robotControlLoop();  // Start the robot control loop
    return 0;
}
