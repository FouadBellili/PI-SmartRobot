#ifndef PATHFINDER_H
#define PATHFINDER_H

#include <stdio.h>
#include "tuple.h"
#include "costMin.h"
#include "reconstruct.h"
#include "heuristicFunction.h"
#include "queue.h"
#include "labyrinth.h"
#include "isPresent.h"

void* pathFinder(Labyrinth* labyrinth);

#endif
