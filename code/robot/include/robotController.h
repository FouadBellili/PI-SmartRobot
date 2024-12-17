#ifndef ROBOT_CONTROLLER_H
#define ROBOT_CONTROLLER_H

#include <stddef.h>

#define DIST_THRESHOLD 10  // Distance threshold for stopping motors (in cm)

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

void CONTROLLER_initRobotController(RobotController* controller);

int CONTROLLER_chargerCommandes(RobotController* controller, const char* cheminFichier);

void CONTROLLER_detruireRobotController(RobotController* controller);

Command CONTROLLER_readCommand(RobotController* controller, int index);
#endif
