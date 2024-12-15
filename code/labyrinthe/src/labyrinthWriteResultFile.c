#include <stdlib.h>
#include <stdio.h>
#include "queue.h"
#include "instruction.h"

const char* getInstructionString(Instruction* currentInstruction){
	switch (*currentInstruction){
		case FORWARD: 
			return "AV";	
		case TURN_LEFT: 
			return "TG";
		case TURN_RIGHT: 
			return "TD";
		default: 
			return "";
		}
}

FILE* labyrinthWriteResultFile(Queue* instructionsQueue){
FILE* file = fopen("resultFile.txt", "w");
while (!QUEUE_isEmpty(instructionsQueue)){
	Instruction* currentInstruction = (Instruction*)QUEUE_dequeue(instructionsQueue);
	const char* instructionToWrite = getInstructionString(currentInstruction);
	fputs(instructionToWrite, file);
	fputc('\n', file);
	}
	fclose(file);	
	return file;
}

