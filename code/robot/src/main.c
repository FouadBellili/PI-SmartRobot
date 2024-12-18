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
                //int detectedLeft=0;
                printf("Tourne à droite!\n");
                MOTORS_turnRight(600);
                delay(300);
                FOLLOWER_read_sensors(&front, &right, &left);
                while (front == 0) // ou bien a teste (!(detectedLeft) || !(right))
                {
                    MOTORS_turnRight(400);
                    FOLLOWER_read_sensors(&front, &right, &left);
                    printf("Sensors: Front=%d, Right=%d, Left=%d\n", front, right, left);
                    //if (left ==1){detectedLeft=1;}
                }
                printf("Stop!\n");
                MOTORS_stopMotors;
                MOTORS_turnLeft(400);
                index++;
                break;
            case LEFT:
                write_on_lcd(handle, 0, 0, TG);
                //int detectedRight=0;
                printf("Tourne à gauche!\n");
                MOTORS_turnLeft(600);
                delay(300);
                FOLLOWER_read_sensors(&front, &right, &left);
                while (left == 0 && front == 0) // ou bien a teste ! ((detectedRight) || !(left))
                {
                    MOTORS_turnLeft(400);
                    FOLLOWER_read_sensors(&front, &right, &left);
                    printf("Sensors: Front=%d, Right=%d, Left=%d\n", front, right, left);
                    //if (right ==1){detectedRight=1; }
                }
                printf("Stop!\n");
                index++;
                break;
        }
        buzzerStop();  // Stop the buzzer while moving
    }
  // Small delay to avoid excessive CPU usage
}

int main() {
    robotControlLoop();  // Start the robot control loop
    return 0;
}
