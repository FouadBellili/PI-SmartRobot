#include <wiringPi.h>
#include <stdio.h>
#include "motors.h"      // Include motor control functions
#include "ultraSound.h"  // Include ultrasonic sensor functions
#include "buzzer.h"      // Include buzzer control functions
#include "lcd_control.h"         // Include LCD control functions
#include "lineFollower.h"        // Include line Follower functions
#include "main.h"
#include "robotController.h"
#include "moveUntilIntersection.h"



void robotControlLoop(const char* cheminFichier) {
    wiringPiSetupGpio();    // Initialize WiringPi library with GPIO pin numbering
    ULTRASOUND_init();      // Initialize ultrasonic sensor
    MOTORS_initMotors();    // Initialize motors
    buzzerInit();           // Initialize the buzzer
    int handle = init_lcd();    // Initialize the LCD screen
    RobotController controller;
    CONTROLLER_initRobotController(&controller);   // Initialize the RobotController
    FOLLOWER_setup();         // Initialize the sensors for line Follower
    int front, right, left;
    int DIST_THRESHOLD=10;
    unsigned int i = 0;
    int notes[] = {262, 294, 330, 349, 392, 440, 494, 523};  // Do, Ré, Mi, Fa, Sol, La, Si, Do
    int duration = 500;  // Duration of each note in milliseconds
    unsigned int index = 0;  // index of the command in robtController
    CONTROLLER_chargerCommandes(&controller, cheminFichier);   // Loading the command into the controller

    while (index < controller.numCommands) {
        float distance = ULTRASOUND_disMeasure();
        printf("Distance: %.2f cm\n", distance);  // Print the current distance

        Command action = CONTROLLER_readCommand(&controller, index);
        printf("Command read: %d\n", action);
        switch (action) {
            case FORWARD:
                write_on_lcd(handle, 0, 0, AV);
                moveUntilIntersection();
                index++;
                break;
            case RIGHT:
                write_on_lcd(handle, 0, 0, TD);
                while () {
                	MOTORS_turnRight(1023);
                	read_sensors(&front, &right, &left);
                	delay(100);
                }
                delay(100);
                index++;
                break;
            case LEFT:
                write_on_lcd(handle, 0, 0, TG);
                while () {
                	MOTORS_turnLeft(1023);
                	read_sensors(&front, &right, &left);
                	delay(100);
                }
                delay(100);
                index++;
                break;
        }

        buzzerStop();  // Stop the buzzer while moving
    }

    delay(500);  // Small delay to avoid excessive CPU usage
}

int main() {
    const char* cheminFichier = "test.txt";
    robotControlLoop(cheminFichier);  // Start the robot control loop
    return 0;
}
