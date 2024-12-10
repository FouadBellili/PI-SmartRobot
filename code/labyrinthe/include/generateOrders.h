#ifndef GENERATEORDERS_H
#define GENERATEORDERS_H

#include "labyrinthe.h"
#include "giveInstruction.h"
#include "queue.h"
#include "instruction.h"
#include "direction.h"

Queue generateOrders(Labyrinthe labyrinthe, Direction entryDirection, Direction exitDirection);

#endif // GENERATEORDERS_H

