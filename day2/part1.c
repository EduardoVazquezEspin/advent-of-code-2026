#include<stdio.h>

#define MAX_VECTOR_CAPACITY 3000

typedef struct CharVector {
	int array[MAX_VECTOR_CAPACITY];
	int length;
} tCharVector;

int getWaypointValue(char c){
    switch(c){
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: return -1;
    };
}

tCharVector readFile(char *fileName){
	FILE *file;
	tCharVector result;
	result.length = 0;

	file = fopen(fileName, "r");

    if(file == NULL){
        result.length = -1;
        return result;
    }

	while(fscanf(file, "%c", &result.array[result.length]) != EOF){
        if(getWaypointValue(result.array[result.length]) != -1)
		    result.length += 1;
	}

	fclose(file);
	return result;
}

int calculateMovement(tCharVector instructions){
    int currentPost = 0;
    int totalMovement = 0;

    for(int i = 0; i<instructions.length; i+=1){
        int nextPos = getWaypointValue(instructions.array[i]);
        int diff = nextPos - currentPost;
        if (diff <= 0)
            diff += 6;
        totalMovement += diff;
        currentPost = nextPos;
    }

    return totalMovement;
}

int main(int argc, char *argv[]){
	if(argc != 2){
		printf("Invalid number of arguments. Pass only puzzle input filename\n");
		return 1;
	}

	tCharVector data = readFile(argv[1]);

    if(data.length == -1){
        printf("Could not read file %s\n", argv[1]);
        return 1;
    }

    int totalMovement = calculateMovement(data);

    printf("Total movement %d\n", totalMovement);
    return 0;
}