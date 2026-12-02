#include<stdio.h>

#define MAX_VECTOR_CAPACITY 3000
#define MAX_ID 1000

typedef struct IntVector {
	int array[MAX_VECTOR_CAPACITY];
	int length;
} tIdVector;

typedef struct CountValue {
	int count;
	int value;
} tCountValue;

typedef struct CountValueVector {
	tCountValue array[MAX_ID];
	int length;
} tCountValueVector;

tIdVector readFile(char *fileName){
	FILE *file;
	tIdVector result;
	result.length = 0;

	file = fopen(fileName, "r");

	while(fscanf(file, "%d", &result.array[result.length]) != EOF){
		result.length += 1;
	}

	fclose(file);
	return result;
}

tCountValueVector computeCount(tIdVector vector){
	int dict[MAX_ID];
	tCountValueVector grouped;

	for(int i = 0; i<MAX_ID; i++){
		dict[i] = 0;
	}

	for(int i = 0; i < vector.length; i++){
		dict[vector.array[i]] += 1;
	}
	
	grouped.length = 0;
	for(int i = 0; i<MAX_ID; i++){
		if(dict[i] != 0){
			grouped.array[grouped.length].value = i;
			grouped.array[grouped.length].count = dict[i];
			grouped.length += 1;
		}
	}

	return grouped;
}

void sortCountValueVector(tCountValueVector *grouped, int start, int end){
	if(start >= end) return;

	int cursor_index = start;
	int pivot_index = end;
	int step = 1;
	tCountValue pivot = grouped->array[pivot_index];

	while((pivot_index - cursor_index) * step > 0){
		tCountValue cursorValue = grouped->array[cursor_index];
		if((pivot.count - cursorValue.count) * step < 0){
			grouped->array[pivot_index] = cursorValue;
			grouped->array[cursor_index] = pivot;
			int x = pivot_index;
			pivot_index = cursor_index;
			cursor_index = x;
			step *= -1;
		}
		cursor_index += step;
	}

	sortCountValueVector(grouped, start, pivot_index - 1);
	sortCountValueVector(grouped, pivot_index + 1, end);
}

int main(int argc, char *argv[]){
	if(argc != 2){
		printf("Invalid number of arguments. Pass only puzzle input filename\n");
		return 1;
	}

	tIdVector data = readFile(argv[1]);

	printf("Total elements %d\n", data.length);

	tCountValueVector grouped = computeCount(data);

	printf("Total different elements %d\n", grouped.length);

	sortCountValueVector(&grouped, 0, grouped.length-1);

	printf("Product is %d\n", grouped.array[grouped.length - 1].value * grouped.array[grouped.length -2].value * grouped.array[grouped.length -3].value);
}