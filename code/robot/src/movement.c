#include <stdio.h>
#include "movement.h"
#include "moteurs.h"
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
			moveForward(500);
		} else {
			stopMotors();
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
			turnRight(500);
		} else {
			stopMotors();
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
			turnLeft(500);
		} else {
			stopMotors();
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
				handleLeft(lcdHandle); 
			case RIGHT: 
				handleRight(lcdHandle); 
			case FORWARD: 
				handleForward(lcdHandle); 
		lcdClear(lcdHandle);
		}
}
			

