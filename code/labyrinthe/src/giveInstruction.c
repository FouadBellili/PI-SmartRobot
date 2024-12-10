#include "giveInstruction.h"

Instruction giveInstruction(int origin, int target, Direction inputDirection) {
    Direction outputDirection = directionTarget(origin, target);
    return directionsToInstruction(inputDirection, outputDirection);
}
