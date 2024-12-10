#include <stdlib.h>
#include <stdio.h>
#include "queue.h"

FILE* labyrintheWriteResultFile(Queue* : instructions){
FILE* file = fopen("resultFile.txt", "w");
while (!QUEUE_isEmpty(instructions)){
	Instruction currentInstruction = QUEUE_dequeue(instructions);
	const char* instToWrite = NULL;
	switch (currentInstruction){
		case "FORWARD": 
			instToWrite = "AV";
		case "TURN_LEFT": 
			instToWrite = "TG";
		case "TURN_RIGHT": 
			instToWrite = "TD";
		default: 
			instToWrite = "";
	}
	fputs(instToWrite, file);
fclose(*file);
return file;
}

