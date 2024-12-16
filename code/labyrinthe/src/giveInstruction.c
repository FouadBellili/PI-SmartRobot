#include "giveInstruction.h"

Instruction giveInstruction(Labyrinth laby, unsigned int currentCell, unsigned int nextCell, Direction entryDirection) {
    Direction targetDirection = directionTarget(laby, currentCell, nextCell);
    return directionsToInstruction(entryDirection, targetDirection); 
}

