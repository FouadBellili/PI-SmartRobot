#ifndef ROBOT_CONTROLLER_H
#define ROBOT_CONTROLLER_H

#include <stddef.h>

typedef enum {
    FORWARD,
    LEFT,
    RIGHT,
    INVALID
} Command;

typedef struct {
    Command* commands;
    size_t numCommands;
} RobotController;



typedef struct {
    Command* commands;
    size_t numCommands;
} RobotController;

void CONTROLLER_initRobotController(RobotController* controller);

int CONTROLLER_chargerCommandes(RobotController* controller);

void CONTROLLER_detruireRobotController(RobotController* controller);

Command CONTROLLER_readCommand(RobotController* controller, int index);
#endif
