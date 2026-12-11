#include<stdio.h>
#include<string.h>
#include "../helpers/vector.h"

#define MAX_SEED_LENGTH 20

typedef enum ReadResult{
    SomethingWentWrong,
    FileNotFound,
    FileNotWellFormatted,
    Ok
} ReadResult;

typedef struct PuzzleInput {
    char seed[MAX_SEED_LENGTH];
    int passwordStart;
    int passwordLength;
    ReadResult readResult;
} PuzzleInput;

PuzzleInput readFile(char *fileName){
	FILE *file;
	PuzzleInput puzzleInput;

	file = fopen(fileName, "r");

    if(file == NULL){
        puzzleInput.readResult = FileNotFound;
        return puzzleInput;
    }
        

    int readSeed = fscanf(file, "Seed: %s\n", puzzleInput.seed);
    int readStart = fscanf(file, "Password start: %d\n", &(puzzleInput.passwordStart));
    int readLength = fscanf(file, "Password length: %d", &(puzzleInput.passwordLength));
    if(!readSeed || !readStart || !readLength){
        puzzleInput.readResult = FileNotWellFormatted;
        return puzzleInput;
    }
    

	fclose(file);
    puzzleInput.readResult = Ok;
    puzzleInput.passwordStart -= 1;
	return puzzleInput;
}

Vector(char) generateSeed(char *initialSeed, int totalLength){
    Vector(char) result = {0};
    int len = strlen(initialSeed);
    for(int i = 0; i<len; i++){
        vector_add(result, initialSeed[i]);
    }
    int iteration = 1;
    while(result.length < totalLength){
        for(int i = 0; i < iteration; i++){
            vector_add(result, result.array[2 * iteration - i - 2]);
        }
        iteration++;
    }
    return result;
}

Vector(char) getSubstring(Vector(char) str, int from, int len){
    Vector(char) result = {0};
    for(int i = 0; i < len; i++){
        vector_add(result, str.array[from + i]);
    }
    vector_add(result, '\0');
    return result;
}

int main(int argc, char *argv[]){
	if(argc != 2){
		printf("Invalid number of arguments. Pass only puzzle input filename\n");
		return 1;
	}

	PuzzleInput puzzle = readFile(argv[1]);
    if(puzzle.readResult != Ok){
        switch(puzzle.readResult){
            case SomethingWentWrong:
                printf("Something went wrong while trying to read file %s\n", argv[1]);
                return 1;
            case FileNotFound:
                printf("Invalid file name %s\n", argv[1]);
                return 1;
            case FileNotWellFormatted:
                printf("Invalid file content %s\n", argv[1]);
                return 1;
        }
    }

    Vector(char) seed = generateSeed(puzzle.seed, puzzle.passwordStart + puzzle.passwordLength);
    Vector(char) password = getSubstring(seed, puzzle.passwordStart, puzzle.passwordLength);

    printf("The password is %s\n", password.array);

    return 0;
}