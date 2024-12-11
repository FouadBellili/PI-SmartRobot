#include <wiringPi.h>
#include <stdio.h>
#include "motors.h"      // Include motor control functions
#include "ultraSound.h"  // Include ultrasonic sensor functions
#include "buzzer.h"      // Include buzzer control functions

#define DIST_THRESHOLD 30  // Distance threshold for stopping motors (in cm)

void robotControlLoop() {
    wiringPiSetupGpio();    // Initialize WiringPi library with GPIO pin numbering
    ULTRASOUND_init();      // Initialize ultrasonic sensor
    MOTORS_initMotors();    // Initialize motors
    buzzerInit();           // Initialize the buzzer

    unsigned int i = 0;
    int notes[] = {262, 294, 330, 349, 392, 440, 494, 523};  // Do, Ré, Mi, Fa, Sol, La, Si, Do
    int duration = 500;  // Duration of each note in milliseconds

    while (1) {
        // Measure the distance from the ultrasonic sensor
        float distance = ULTRASOUND_disMeasure();
        printf("Distance: %.2f cm\n", distance);  // Print the current distance

        // Move forward as long as no obstacle is detected (distance > threshold)
        if (distance > DIST_THRESHOLD) {
            MOTORS_moveForward(1023);  // Move forward at 50% speed
            buzzerStop();  // Stop the buzzer while moving
        } else {
            // Stop if an obstacle is detected (distance <= threshold)
            printf("Obstacle detected, stopping motors...\n");
            MOTORS_stopMotors();  // Stop motors

            // Play a tone using the existing playTone() function
            playTone(notes[i % 8], duration);  // Play the next note in the sequence
            buzzerStop();  // Ensure the buzzer is stopped after playing the tone
            i++;  // Increment the note index for the next obstacle detection
        }

        delay(500);  // Small delay to avoid excessive CPU usage
    }
}

int main() {
    robotControlLoop();  // Start the robot control loop
    return 0;
}
