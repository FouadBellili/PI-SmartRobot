#include "robot_controller.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initRobotController(RobotController* controller) {
    controller->commandes = NULL;
    controller->nombreCommandes = 0;
}

Commande convertirCommande(const char* ligne) {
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

int chargerCommandes(RobotController* controller, const char* cheminFichier) {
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
        if (convertirCommande(ligne) != INVALIDE) {
            compteur++;
        }
    }

    rewind(fichier);
    controller->commandes = malloc(compteur * sizeof(Commande));
    if (!controller->commandes) {
        perror("Erreur lors de l'allocation de mémoire");
        fclose(fichier);
        return -1;
    }

    size_t index = 0;
    while (fgets(ligne, sizeof(ligne), fichier)) {
        ligne[strcspn(ligne, "\n")] = '\0';
        Commande cmd = convertirCommande(ligne);
        if (cmd != INVALIDE) {
            controller->commandes[index++] = cmd;
        }
    }
    controller->nombreCommandes = compteur;

    fclose(fichier);
    return 0;
}

void detruireRobotController(RobotController* controller) {
    if (controller->commandes) {
        free(controller->commandes);
        controller->commandes = NULL;
    }
    controller->nombreCommandes = 0;
}

Commande CONTROLLER_readCommand(RobotController* controller, int index) {

    return controller.commands[index];
}
