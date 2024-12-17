#include "robotController.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

int CONTROLLER_chargerCommandes(RobotController* controller, const char* cheminFichier) {
    FILE* fichier = fopen(cheminFichier, "r");
    if (!fichier) {
        perror("Erreur lors de l'ouverture du fichier");
        return -1;
    }

    char ligne[256];
    size_t compteur = 0;
    while (fgets(ligne, sizeof(ligne), fichier)) {
        // Supprimer le caractère de fin de ligne
        ligne[strcspn(ligne, "\n")] = '\0';
        if (convertirCommande(ligne) != INVALID) {
            compteur++;
        }
    }

    rewind(fichier);
    controller->commands = malloc(compteur * sizeof(Command));
    if (!controller->commands) {
        perror("Erreur lors de l'allocation de mémoire");
        fclose(fichier);
        return -1;
    }

    size_t index = 0;
    while (fgets(ligne, sizeof(ligne), fichier)) {
        ligne[strcspn(ligne, "\n")] = '\0';
        Command cmd = convertirCommande(ligne);
        if (cmd != INVALID) {
            controller->commands[index++] = cmd;
        }
    }
    controller->numCommands = compteur;

    fclose(fichier);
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
