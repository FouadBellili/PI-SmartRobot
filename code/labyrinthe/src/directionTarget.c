#include "directionTarget.h"
#include <stdio.h>

Direction directionTarget(Labyrinth laby, int origin, int target) {

printf("Origin: %d, Target: %d\n", origin, target);

    if (target == origin + 1) {
        return RIGHT;
    } else if (target == origin - 1) {
        return LEFT;
    } else if (target == origin - laby.width) { // Si l'on se déplace verticalement
        return UP;
    } else if (target == origin + laby.width) {
        return DOWN;
    }
    return INVALID_DIRECTION; // Cas où aucune direction valide n'est trouvée
}


