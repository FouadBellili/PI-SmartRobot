#include "directionsToInstruction.h"
#include <stdio.h>

Instruction directionsToInstruction(Direction currentDirection, Direction targetDirection) {
    printf("Checking directions: Current = %d, Target = %d\n", currentDirection, targetDirection);
    
    if (currentDirection == targetDirection) {
        return AV;  // Pas de changement, avancer
    } else if (currentDirection == UP && targetDirection == LEFT) {
        return TG;  // Tourner à gauche
    } else if (currentDirection == UP && targetDirection == RIGHT) {
        return TD;  // Tourner à droite
    } else if (currentDirection == LEFT && targetDirection == UP) {
        return TD;  // Tourner à droite
    } else if (currentDirection == LEFT && targetDirection == DOWN) {
        return TG;  // Tourner à gauche
    } else if (currentDirection == RIGHT && targetDirection == UP) {
        return TG;  // Tourner à gauche
    } else if (currentDirection == RIGHT && targetDirection == DOWN) {
        return TD;  // Tourner à droite
    } else if (currentDirection == DOWN && targetDirection == LEFT) {
        return TD;  // Tourner à droite
    } else if (currentDirection == DOWN && targetDirection == RIGHT) {
        return TG;  // Tourner à gauche
    } else if (currentDirection == UP && targetDirection == DOWN) {
        return INVALID_INSTRUCTION;
    } else if (currentDirection == DOWN && targetDirection == UP) {
        return INVALID_INSTRUCTION;
    } else if (currentDirection == LEFT && targetDirection == RIGHT) {
        return INVALID_INSTRUCTION;
    } else if (currentDirection == RIGHT && targetDirection == LEFT) {
        return INVALID_INSTRUCTION;
    }
    
    return INVALID_INSTRUCTION;  // En cas de direction invalide
}

