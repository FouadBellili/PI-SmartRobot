#include <wiringPi.h>
#include <stdio.h>
#include "motors.h"
#include "ultraSound.h"
#include "buzzer.h"
#include "lcd_control.h"
#include "lineFollower.h"
#include "main.h"
#include "robotController.h"
#include "moveUntilIntersection.h"

void robotControlLoop() {
    wiringPiSetupGpio();
    ULTRASOUND_init();
    MOTORS_initMotors();
    buzzerInit();
    int handle = init_lcd();
    RobotController controller;
    CONTROLLER_initRobotController(&controller);
    FOLLOWER_setup();
    int front, right, left;
    unsigned int index = 0;
    CONTROLLER_chargerCommandes(&controller);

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
                while (left == 0) // ou bien a teste (!(detectedLeft) || !(right))
                {
                    MOTORS_turnRight(400);
                    FOLLOWER_read_sensors(&front, &right, &left);
                    printf("Sensors: Front=%d, Right=%d, Left=%d\n", front, right, left);
                    //if (left ==1){detectedLeft=1;}
                }
                printf("Stop!\n");
                MOTORS_stopMotors();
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
            default:
                break;
        }
        buzzerStop();
    }

}

int main() {
    robotControlLoop();  
    return 0;
}
