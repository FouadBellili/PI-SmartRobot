#include "generateOrders.h"
#include "giveInstruction.h"
#include "pathfinding.h" // Assuming this provides `findPath`

Queue generateOrders(Labyrinth labyrinth, Direction entryDirection, Direction exitDirection) {
    int index = 0;
    Queue path = findPath(labyrinth);
    Queue instructions = createQueue(); // Create a queue for instructions
    Cell currentCell = front(path);
    Cell targetCell = back(path);

    while (!equals(currentCell, targetCell)) {
        enqueue(instructions, giveInstruction(currentCell, peekNext(path, index), entryDirection));
        index++;
        currentCell = peek(path, index); // Update current cell
    }

    return instructions;
}

