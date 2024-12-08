#ifndef BUZZER_H
#define BUZZER_H

// Définir le pin du buzzer (à adapter selon votre configuration)
#define BUZZER_PIN 16

// Prototype des fonctions
void buzzerInit(void);
void playTone(int frequency, int duration);
void buzzerStop(void);

#endif // BUZZER_H
