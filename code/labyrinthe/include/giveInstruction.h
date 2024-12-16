#ifndef GIVEINSTRUCTION_H
#define GIVEINSTRUCTION_H

#include "direction.h"
#include "instruction.h"
#include "directionTarget.h"
#include "directionsToInstruction.h"
#include "labyrinth.h"

Instruction giveInstruction(Labyrinth laby, unsigned int currentCell, unsigned int nextCell, Direction entryDirection);

#endif // GIVEINSTRUCTION_H

