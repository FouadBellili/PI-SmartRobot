#include <wiringPi.h>
#include "buzzer.h"

// Initialisation du buzzer
void buzzerInit(void) {
    pinMode(BUZZER_PIN, OUTPUT); // Configure le pin du buzzer comme sortie
    digitalWrite(BUZZER_PIN, LOW); // Assure que le buzzer est éteint au départ
}

// Joue une note avec une fréquence et une durée spécifiques
void playTone(int frequency, int duration) {
    int halfPeriod = 1000000 / (2 * frequency); // Durée d'une demi-période en microsecondes
    int cycles = (duration * 1000) / (2 * halfPeriod); // Nombre de cycles complets

    for (int i = 0; i < cycles; i++) {
        digitalWrite(BUZZER_PIN, HIGH); // Allume le buzzer
        delayMicroseconds(halfPeriod); // Attends la demi-période
        digitalWrite(BUZZER_PIN, LOW);  // Éteint le buzzer
        delayMicroseconds(halfPeriod); // Attends la demi-période
    }
}
void buzzerStop(void) {
    digitalWrite(BUZZER_PIN, LOW);  // Éteint le buzzer
}
