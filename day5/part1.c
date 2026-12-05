#include <stdio.h>
#include "microwave.h"
#include "../helpers/sorted_vector.h"

#define MAX_BUTTON_LENGTH 8

Vector(MicrowaveButton) readFile(char *fileName){
	FILE *file;
	Vector(MicrowaveButton) result = {0};
    char input[MAX_BUTTON_LENGTH];

	file = fopen(fileName, "r");

    if(file == NULL)
        return result;

	while(fscanf(file, "%s", input) != EOF){
        MicrowaveButton button = ParseButton(input);
        vector_add(result, button);
	}

	fclose(file);
	return result;
}

int main(int argc, char *argv[]){
	if(argc != 2){
		printf("Invalid number of arguments. Pass only puzzle input filename\n");
		return 1;
	}

	Vector(MicrowaveButton) microwave = readFile(argv[1]);
    if(microwave.length == 0){
        printf("Invalid file name %s\n", argv[1]);
        return 1;
    }

    Vector(int) initialValues = {0};
    vector_add(initialValues, 0);

    Vector(int) firstValues = CalculateAllAvailableNumbers(microwave, initialValues, __INT_MAX__);
    Vector(int) secondValues = CalculateAllAvailableNumbers(microwave, firstValues, __INT_MAX__);
    Vector(int) thirdValues = CalculateAllAvailableNumbers(microwave, secondValues, __INT_MAX__);

    int total = 0;
    for(int i = 0; i<thirdValues.length; i += 1)
        total += thirdValues.array[i];

    printf("Total value %d\n", total);
    return 0;
}