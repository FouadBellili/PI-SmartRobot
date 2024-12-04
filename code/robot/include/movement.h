#ifndef MOVEMENT_H
#define MOVEMENT_H

void MOVEMENT_handleForward(int lcdHandle);

void MOVEMENT_handleRight(int lcdHandle);

void MOVEMENT_handleLeft(int lcdHandle);

void MOVEMENT_robotLogic(RobotController* controller, int lcdHandle);

#endif
