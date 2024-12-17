#ifndef ROBOT_CONTROL_H
#define ROBOT_CONTROL_H

#include <wiringPi.h>
#include <stdio.h>
#include "motors.h"      // Include motor control functions
#include "ultraSound.h"  // Include ultrasonic sensor functions
#include "buzzer.h"      // Include buzzer control functions
#include "lcd_control.h" // Include LCD control functions
#include "lineFollower.h" // Include line follower sensor functions

// Fonction principale pour contrôler le robot
void robotControlLoop(const char*);

#endif // ROBOT_CONTROL_H
