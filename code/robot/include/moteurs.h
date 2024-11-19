#ifndef MOTEURS_H
#define MOTEURS_H

#define MOTEUR1_EN 12
#define MOTEUR1_IN1 23
#define MOTEUR1_IN2 24

#define MOTEUR2_EN 13
#define MOTEUR2_IN1 17
#define MOTEUR2_IN2 27

void initMoteurs();
void avancer(int vitesse);
void reculer(int vitesse);
void arreter()
void tournerGauche(int vitesse);
void tournerDroite(int vitesse);

#endif

