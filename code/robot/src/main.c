#include <wiringPi.h>
#include <stdio.h>
#include "motors.h"      // Include motor control functions
#include "ultraSound.h"  // Include ultrasonic sensor functions
#include "buzzer.h"      // Include buzzer control functions
#include "lcd_control.h"         // Include LCD control functions
#include "lineFollower.h"        // Include line Fillower functions
#include "main.h"
#include "robotController.h"

#define DIST_THRESHOLD 30  // Distance threshold for stopping motors (in cm)

void robotControlLoop(const char* cheminFichier) {
    wiringPiSetupGpio();    // Initialize WiringPi library with GPIO pin numbering
    ULTRASOUND_init();      // Initialize ultrasonic sensor
    MOTORS_initMotors();    // Initialize motors
    buzzerInit();           // Initialize the buzzer
    int handle;
	handle = init_lcd();    // Initialize the LCD screen
    RobotController controller;
    CONTROLLER_initRobotController(&controller);   // Initialize the RobotController
    FOLLOWER_setup();         // Initialize the sensors for line Follower
    int front, right, left;
    unsigned int i = 0;
    int notes[] = {262, 294, 330, 349, 392, 440, 494, 523};  // Do, Ré, Mi, Fa, Sol, La, Si, Do
    int duration = 500;  // Duration of each note in milliseconds
    unsigned int index =0;  // index of the command in robtController
    CONTROLLER_chargerCommandes(&controller, cheminFichier);   //Loading the command into the controller
    while (1) {
        // Measure the distance from the ultrasonic sensor
        float distance = ULTRASOUND_disMeasure();
        printf("Distance: %.2f cm\n", distance);  // Print the current distance
        // Move forward as long as no obstacle is detected (distance > threshold)
        if (distance > DIST_THRESHOLD) {
            while (index <= controller.numCommands) {
            Command action = CONTROLLER_readCommand(&controller, index);
                switch (action){
		        case FORWARD:
			        MOTORS_moveForward(1023);  // Move forward at 50% speed
                    write_on_lcd(handle,0,0, AV);
                    FOLLOWER_read_sensors(&front, &right, &left);
                    while (!(front == 1 && (right == 1 || left == 1 ))|| !(right == 1 && left == 1 && front == 0) || !(right == 1 && left == 0 && front == 0)||!(right == 0 && left == 1 && front == 0)){
                        FOLLOWER_read_sensors(&front, &right, &left);
                        MOTORS_adjust_direction(front, right, left);
                        // Ajouter un délai si nécessaire
                        delay(100);
                    }
                    index++;
			        break;
		        case RIGHT:
                    MOTORS_turnRight(1023);
                    write_on_lcd(handle,0,0, TD);
                    FOLLOWER_read_sensors(&front, &right, &left);
                    while (!(front == 1 && (right == 1 || left == 1 ))|| !(right == 1 && left == 1 && front == 0) || !(right == 1 && left == 0 && front == 0)||!(right == 0 && left == 1 && front == 0)){
                        FOLLOWER_read_sensors(&front, &right, &left);
                        MOTORS_adjust_direction(front, right, left);
                        // Ajouter un délai si nécessaire
                        delay(100);
                    }
                    index++;
			        break;
		        case LEFT:
                    MOTORS_turnLeft(1023);
			        write_on_lcd(handle,0,0, TG);
                    FOLLOWER_read_sensors(&front, &right, &left);
                    while (!(front == 1 && (right == 1 || left == 1 ))|| !(right == 1 && left == 1 && front == 0) || !(right == 1 && left == 0 && front == 0)||!(right == 0 && left == 1 && front == 0)){
                        FOLLOWER_read_sensors(&front, &right, &left);
                        MOTORS_adjust_direction(front, right, left);
                        // Ajouter un délai si nécessaire
                        delay(100);
                    }
                    index++;
		    	    break;
                }
	        }

            buzzerStop();  // Stop the buzzer while moving
        } else {
            // Stop if an obstacle is detected (distance <= threshold)
            printf("Obstacle detected, stopping motors...\n");
            MOTORS_stopMotors();  // Stop motors

            // Play a tone using the existing playTone() function
            write_on_lcd(handle, 0, 0, STOP);
            playTone(notes[i % 8], duration);  // Play the next note in the sequence
            buzzerStop();  // Ensure the buzzer is stopped after playing the tone
            i++;  // Increment the note index for the next obstacle detection
        }

        delay(500);  // Small delay to avoid excessive CPU usage
    }
}

int main() {
    const char* cheminFichier = "test.txt";
    robotControlLoop(cheminFichier);  // Start the robot control loop
    return 0;
}
