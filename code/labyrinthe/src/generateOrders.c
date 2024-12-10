#include "generateOrders.h"
#include "giveInstruction.h"
#include "pathfinding.h" // Assuming this provides `findPath`

Queue generateOrders(Labyrinthe labyrinthe, Direction entryDirection, Direction exitDirection) {
    int index = 0;
    Queue path = findPath(labyrinthe);
    Queue instructions = createQueue(); // Create a queue for instructions
    unsigned int currentCell = front(path);
    unsigned int targetCell = back(path);

    while (!equals(currentCell, targetCell)) {
        enqueue(instructions, giveInstruction(currentCell, peekNext(path, index), entryDirection));
        index++;
        currentCell = peek(path, index); // Update current cell
    }

    return instructions;
}

