#include <wiringPi.h>
#include <stdio.h>
#include "motors.h"      // Include motor control functions
#include "ultraSound.h"  // Include ultrasonic sensor functions
#include "buzzer.h"      // Include buzzer control functions
#include "lcd_control.h"         // Include LCD control functions
#include "lineFollower.h"        // Include line Follower functions
#include "main.h"
#include "robotController.h"     // Include robotController functions
#include "moveUntilIntersection.h"	//Include moveUntilIntersection function

// Define constants
#define DELAY_TIME 100
#define TURN_DURATION 500

void robotControlLoop() {
    wiringPiSetupGpio();    // Initialize WiringPi library with GPIO pin numbering
    ULTRASOUND_init();      // Initialize ultrasonic sensor
    MOTORS_initMotors();    // Initialize motors
    buzzerInit();           // Initialize the buzzer
    int handle = init_lcd();    // Initialize the LCD screen
    RobotController controller;
    CONTROLLER_initRobotController(&controller);   // Initialize the RobotController
    FOLLOWER_setup();         // Initialize the sensors for line Follower
    int front, right, left;
    unsigned int index = 0;  // index of the command in robotController
    CONTROLLER_chargerCommandes(&controller);   // Loading the command into the controller

    while (index < controller.numCommands) {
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
                delay(DELAY_TIME);
                while (1) {
                    MOTORS_turnRight(TURN_DURATION);
                    FOLLOWER_read_sensors(&front, &right, &left);
                    if (front) {
                        break;
                    }
                }
                index++;
                break;
            case LEFT:
                write_on_lcd(handle, 0, 0, TG);
                delay(DELAY_TIME);
                while (1) {
                    MOTORS_turnLeft(TURN_DURATION);
                    FOLLOWER_read_sensors(&front, &right, &left);
                    if (front) {
                        break;
                    }
                }
                index++;
                break;
        }
        buzzerStop();  // Stop the buzzer while moving
    }

    delay(500);  // Small delay to avoid excessive CPU usage
}

int main() {
    robotControlLoop();  // Start the robot control loop
    return 0;
}
