#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "robotController.h"

// Assumant que les types Command et RobotController sont définis ailleurs

void CONTROLLER_initRobotController(RobotController* controller) {
    controller->commands = NULL;
    controller->numCommands = 0;
}

Command convertirCommande(const char* ligne) {
    if (strcmp(ligne, "AV") == 0) {
        return FORWARD;
    } else if (strcmp(ligne, "TG") == 0) {
        return LEFT;
    } else if (strcmp(ligne, "TD") == 0) {
        return RIGHT;
    } else {
        return INVALID;
    }
}

int CONTROLLER_chargerCommandes(RobotController* controller) {
    char ligne[256];
    size_t compteur = 0;

    // Premier passage pour compter le nombre de commandes valides
    while (fscanf(stdin, "%255s", ligne) == 1) {
        Command cmd = convertirCommande(ligne);
        printf("Ligne lue: %s, Commande convertie: %d\n", ligne, cmd); // Message de débogage
        if (cmd != INVALID) {
            compteur++;
        }
    }

    // Allouer de la mémoire pour les commandes
    controller->commands = malloc(compteur * sizeof(Command));
    if (!controller->commands) {
        perror("Erreur lors de l'allocation de mémoire");
        return -1;
    }

    // Réinitialiser le flux d'entrée standard
    rewind(stdin);

    size_t index = 0;
    // Deuxième passage pour stocker les commandes valides
    while (fscanf(stdin, "%255s", ligne) == 1) {
        Command cmd = convertirCommande(ligne);
        printf("Ligne lue: %s, Commande convertie: %d\n", ligne, cmd); // Message de débogage
        if (cmd != INVALID) {
            controller->commands[index++] = cmd;
        }
    }
    controller->numCommands = compteur;

    return 0;
}

void detruireRobotController(RobotController* controller) {
    if (controller->commands) {
        free(controller->commands);
        controller->commands = NULL;
    }
    controller->numCommands = 0;
}

Command CONTROLLER_readCommand(RobotController* controller, int index) {
    return controller->commands[index];
}
