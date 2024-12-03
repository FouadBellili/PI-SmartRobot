#include "directionTarget.h"

Direction directionTarget(int origin, int target) {
    if (target < origin - 1)
        return UP;
    else if (target == origin + 1)
        return RIGHT;
    else if (target == origin - 1)
        return LEFT;
    else if (target > origin + 1)
        return DOWN;
    return INVALID_DIRECTION; // Add a default case if necessary
}

