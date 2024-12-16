#include "giveInstruction.h"
#include <stdio.h>

Instruction giveInstruction(Labyrinth laby, unsigned int currentCell, unsigned int nextCell, Direction entryDirection) {
    Direction targetDirection = directionTarget(laby, currentCell, nextCell);
    
    // Ajout de débogage pour voir les directions
    printf("Current Direction: %d, Target Direction: %d\n", entryDirection, targetDirection);
    
    return directionsToInstruction(entryDirection, targetDirection); 
}

