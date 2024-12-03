#include "directionsToInstruction.h"

Instruction directionsToInstruction(Direction entryDirection, Direction exitDirection) {
    if (entryDirection == exitDirection)
        return FORWARD;
    else if (entryDirection == UP && exitDirection == LEFT)
        return TURN_LEFT;
    else if (entryDirection == UP && exitDirection == RIGHT)
        return TURN_RIGHT;
    else if (entryDirection == LEFT && exitDirection == UP)
        return TURN_RIGHT;
    else if (entryDirection == LEFT && exitDirection == DOWN)
        return TURN_LEFT;
    else if (entryDirection == RIGHT && exitDirection == UP)
        return TURN_LEFT;
    else if (entryDirection == RIGHT && exitDirection == DOWN)
        return TURN_RIGHT;
    else if (entryDirection == DOWN && exitDirection == LEFT)
        return TURN_RIGHT;
    else if (entryDirection == DOWN && exitDirection == RIGHT)
        return TURN_LEFT;
    else if (entryDirection == UP && exitDirection == DOWN)
        return U_TURN;
    else if (entryDirection == DOWN && exitDirection == UP)
        return U_TURN;
    else if (entryDirection == LEFT && exitDirection == RIGHT)
        return U_TURN;
    else if (entryDirection == RIGHT && exitDirection == LEFT)
        return U_TURN;
    return INVALID_INSTRUCTION; // Add a default case
}

