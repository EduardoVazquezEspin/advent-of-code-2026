#include<stdio.h>
#include<string.h>
#include "../helpers/vector.h"

#define MAX_SEED_LENGTH 20
#define START_OFFSET 0//100000000000000

typedef enum ReadResult{
    SomethingWentWrong,
    FileNotFound,
    FileNotWellFormatted,
    Ok
} ReadResult;

typedef struct PuzzleInput {
    char seed[MAX_SEED_LENGTH];
    size_t passwordStart;
    size_t passwordLength;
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
    int readStart = fscanf(file, "Password start: %zu\n", &(puzzleInput.passwordStart));
    int readLength = fscanf(file, "Password length: %zu", &(puzzleInput.passwordLength));
    if(!readSeed || !readStart || !readLength){
        puzzleInput.readResult = FileNotWellFormatted;
        return puzzleInput;
    }
    

	fclose(file);
    puzzleInput.readResult = Ok;
    puzzleInput.passwordStart -= 1;
    puzzleInput.passwordStart += START_OFFSET;
	return puzzleInput;
}


// Stores the minimal strict bound of every iteration
// Iteration 0 every position < seedLength is defined
// Iteration 1 every position < seedLength + 1 
// Iteration 2 every position < seedLength + 3
Vector(size_t) generateIterationMapping(size_t seedLength, size_t targetLength){
    Vector(size_t) result = {0};
    vector_add(result, seedLength);

    for(size_t iteration = 1; result.array[result.length-1] < targetLength; iteration++){
        vector_add(result, result.array[result.length-1] + iteration);
    }

    return result;
}

Vector(char) getSubstring(Vector(char) str, size_t from, size_t len){
    Vector(char) result = {0};
    for(size_t i = 0; i < len; i++){
        vector_add(result, str.array[from + i]);
    }
    vector_add(result, '\0');
    return result;
}

size_t findIteration(size_t position, Vector(size_t) iterationMapping){
    size_t _binary_search__min = 0; 
    size_t _binary_search__max = iterationMapping.length -1; 
    while(_binary_search__min + 1 < _binary_search__max){
        size_t _binary_search__mid = (_binary_search__min + _binary_search__max) / 2; 
        if(iterationMapping.array[_binary_search__mid] > position){
            _binary_search__max = _binary_search__mid;
        } else {
            _binary_search__min = _binary_search__mid + 1;
        }
    } 
    if(iterationMapping.array[_binary_search__min] <= position)
        return _binary_search__max;
    return _binary_search__min; 
}

char getMappedChar(char *initialSeed, size_t position, Vector(size_t) iterationMapping){
    while(position >= iterationMapping.array[0]){
        size_t iteration = findIteration(position, iterationMapping);
        position = iteration - 1 + (iterationMapping.array[iteration] - position - 1);
    }
    return initialSeed[position];
}

Vector(char) generatePassword(PuzzleInput puzzle, Vector(size_t) iterationMapping){
    Vector(char) result = {0};
    for(size_t i = 0; i < puzzle.passwordLength; i++){
        char mappedChar = getMappedChar(puzzle.seed, puzzle.passwordStart + i, iterationMapping);
        vector_add(result, mappedChar);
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

    Vector(size_t) iterationMapping = generateIterationMapping(strlen(puzzle.seed), puzzle.passwordStart + puzzle.passwordLength);
    Vector(char) password = generatePassword(puzzle, iterationMapping);
    //Vector(char) password = getSubstring(seed.seed, (puzzle.passwordStart - seed.offset) % seed.periodicity + seed.offset, puzzle.passwordLength);

    printf("The password is %s\n", password.array);

    return 0;
}