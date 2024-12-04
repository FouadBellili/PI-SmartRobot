#include <stdio.h>
#include "movement.h"
#include "motors.h"
#include "lineFollower.h"
#include "robotController.h"
#include "ultraSound.h"
#include "buzzer.h"
#include "lcd.h"

void MOVEMENT_handleForward(int lcdHandle) {
	write_on_lcd(handle,0,0, AV);
	while (FOLLOWER_frontRead() != 0 and FOLLOWER_lateralRead() = 0) {
		float distance = ULTRASOUND_disMeasure();
		if (distance > DIST_THRESHOLD) {
			i=0;
			MOTORS_moveForward(500);
		} else {
			MOTORS_stopMotors();
			i=i+1;
			playtone(notes[(i%8)+1], duration);
		}
	}
	delay(10);
}

void MOVEMENT_handleRight(int lcdHandle) {
	write_on_lcd(handle,0,0, TD);
	while (FOLLOWER_frontRead() != 0 and FOLLOWER_lateralRead() = 0) {
		float distance = ULTRASOUND_disMeasure();
		if (distance > DIST_THRESHOLD) {
			i=0;
			MOTORS_turnRight(500);
		} else {
			MOTORS_stopMotors();
			i=i+1;
			playtone(notes[(i%8)+1], duration);
		}
	}
	delay(10);
}

void MOVEMENT_handleLeft(int lcdHandle) {
	write_on_lcd(handle,0,0, TG);
	while (FOLLOWER_frontRead() != 0 and FOLLOWER_lateralRead() = 0) {
		float distance = ULTRASOUND_disMeasure();
		if (distance > DIST_THRESHOLD) {
			i=0;
			MOTORS_turnLeft(500);
		} else {
			MOTORS_stopMotors();
			i=i+1;
			playtone(notes[(i%8)+1], duration);
		}
	}
	delay(10);
}

void MOVEMENT_robotLogic(RobotController* controller, int lcdHandle){
	FOLLOWER_setup();
	for (size_t compteur = 0; compteur < (*controller).numCommands; compteur++) {
		command = CONTROLLER_readCommand(controller, compteur);
		switch (command) {
			case LEFT: 
				MOVEMENT_handleLeft(lcdHandle); 
			case RIGHT: 
				MOVEMENT_handleRight(lcdHandle); 
			case FORWARD: 
				MOVEMENT_handleForward(lcdHandle); 
		lcdClear(lcdHandle);
		}
}
			

