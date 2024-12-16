#ifndef GENERATEORDERS_H
#define GENERATEORDERS_H

#include "labyrinth.h"
#include "giveInstruction.h"
#include "queue.h"
#include "instruction.h"
#include "direction.h"
#include "pathFinder.h"
#include <stdlib.h>

Queue* generateOrders(const char* filepath, Direction entryDirection, Direction exitDirection);

#endif // GENERATEORDERS_H

