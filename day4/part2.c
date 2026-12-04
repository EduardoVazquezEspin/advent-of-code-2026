#include<stdio.h>
#include<string.h>
#include"../helpers/vector.h"

#define MAX_LINE_LENGTH 100
#define UNDEFINED_CHAR '?'

Vector(char) readFile(char *fileName){
	FILE *file;
	Vector(char) result = {0};
    char input[MAX_LINE_LENGTH];

	file = fopen(fileName, "r");

    if(file == NULL)
        return result;

	while(fscanf(file, "%s", input) != EOF){
        int size = strlen(input);
        for(size_t i = 0; i < size; i+= 1){
            vector_add(result, input[i]);
        }
	}

	fclose(file);
	return result;
}

int isValidLength(Vector(char) target, int length){
    for(int i = 0; i< length; i++){
        char assignedChar = UNDEFINED_CHAR;
        int position = i;
        while(position < target.length){
            char c = target.array[position];
            if(assignedChar == UNDEFINED_CHAR)
                assignedChar = c;
            else if (c != UNDEFINED_CHAR && c != assignedChar)
                return 0;
            position += length;
        }
    }
    return 1;
}

int findMinimumInstructions(Vector(char) target){
    for(int i = 1; i<target.length; i += 1)
        if(isValidLength(target, i)) 
            return i;

    return target.length;
}

int main(int argc, char *argv[]){
	if(argc != 2){
		printf("Invalid number of arguments. Pass only puzzle input filename\n");
		return 1;
	}

	Vector(char) data = readFile(argv[1]);
    if(data.capacity == 0){
        printf("Could not read file %s\n", argv[1]);
        return 1;
    }

    printf("Total value %d\n", findMinimumInstructions(data));
    return 0;
}