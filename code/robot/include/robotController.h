#ifndef ROBOT_CONTROLLER_H
#define ROBOT_CONTROLLER_H

#include <stddef.h>

typedef enum {
    AVANCER,
    TOURNER_GAUCHE,
    TOURNER_DROITE,
    INVALIDE
} Commande;

typedef struct {
    Commande* commandes;
    size_t nombreCommandes;
} RobotController;

void initRobotController(RobotController* controller);

int chargerCommandes(RobotController* controller, const char* cheminFichier);

void detruireRobotController(RobotController* controller);

#endif
