#include <wiringPi.h>
#include <stdio.h>
#include "lineFollower.h"  // Include header for line sensor control

int main() {
    // Initialisation de WiringPi
    wiringPiSetupGpio();  
    printf("Initialisation des capteurs de ligne...\n");

    // Configuration des capteurs
    FOLLOWER_setup();

    printf("Test des capteurs de ligne en cours...\n");
    printf("Appuyez sur Ctrl+C pour arrêter le test.\n");

    while (1) {
        // Lire les données des capteurs latéraux
        int lateralState = FOLLOWER_lateralRead();

        // Lire les données du capteur frontal
        int frontState = FOLLOWER_frontRead();

        // Afficher les états des capteurs
        printf("Capteur gauche/droit : %d, Capteur avant : %d\n", lateralState, frontState);

        delay(500);  // Pause de 500 ms pour éviter les lectures trop fréquentes
    }

    return 0;
}
