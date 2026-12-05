#include <stdio.h>
#include "microwave.h"
#include "../helpers/sorted_vector.h"

#define MAX_BUTTON_LENGTH 8
#define MAX_NUMBER 9999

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

    Vector(int) values = {0};
    vector_add(values, 0);

    int maxNumber = 9999;
    int prevTotal;
    int total = 0;
    do {
        prevTotal = total;
        values = CalculateAllAvailableNumbers(microwave, values, maxNumber);
        total = 0;
        for(int i = 0; i<values.length; i += 1)
            total += values.array[i];
    } while (total != prevTotal);

    printf("Total value %d\n", total);
    return 0;
}