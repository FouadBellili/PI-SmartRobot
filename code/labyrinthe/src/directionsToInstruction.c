#include "directionsToInstruction.h"

Instruction directionsToInstruction(Direction entryDirection, Direction exitDirection) {
    if (entryDirection == exitDirection)
        return AV;
    else if (entryDirection == UP && exitDirection == LEFT)
        return TG;
    else if (entryDirection == UP && exitDirection == RIGHT)
        return TD;
    else if (entryDirection == LEFT && exitDirection == UP)
        return TD;
    else if (entryDirection == LEFT && exitDirection == DOWN)
        return TG;
    else if (entryDirection == RIGHT && exitDirection == UP)
        return TG;
    else if (entryDirection == RIGHT && exitDirection == DOWN)
        return TD;
    else if (entryDirection == DOWN && exitDirection == LEFT)
        return TD;
    else if (entryDirection == DOWN && exitDirection == RIGHT)
        return TG;
    else if (entryDirection == UP && exitDirection == DOWN)
        return INVALID_INSTRUCTION;
    else if (entryDirection == DOWN && exitDirection == UP)
        return INVALID_INSTRUCTION;
    else if (entryDirection == LEFT && exitDirection == RIGHT)
        return INVALID_INSTRUCTION;
    else if (entryDirection == RIGHT && exitDirection == LEFT)
        return INVALID_INSTRUCTION;
}

