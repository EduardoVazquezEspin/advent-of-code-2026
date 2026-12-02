#include<stdio.h>
#include<stdbool.h>

#define MAX_VECTOR_CAPACITY 3000
#define WAYPOINT_TYPES 6

typedef struct IntArray{
    int array[WAYPOINT_TYPES];
    int length;
} tIntArray;

int preferences[WAYPOINT_TYPES][WAYPOINT_TYPES] = {
    {0, 5, 4, 3, 2, 1},
    {1, 0, 5, 4, 3, 2},
    {2, 1, 0, 5, 4, 3},
    {3, 2, 1, 0, 5, 4},
    {4, 3, 2, 1, 0, 5},
    {5, 4, 3, 2, 1, 0}
};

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

tIntArray readFile(char *fileName){
	FILE *file;
	tIntArray result;
    char c;

	file = fopen(fileName, "r");

    if(file == NULL){
        result.length = -1;
        return result;
    }
        

    for(int i = 0; i<WAYPOINT_TYPES; i += 1)
        result.array[i] = 0;

	while(fscanf(file, "%c", &c) != EOF){
        int value = getWaypointValue(c);
        if(value != -1)
		    result.array[value] += 1;
	}

	fclose(file);

	return result;
}

int calculateGreedyMovement(tIntArray waypointCount){
    int currentPost = 0;
    int totalMovement = 0;
    int totalCount = 0;
    for(int i = 0; i< WAYPOINT_TYPES; i += 1)
        totalCount += waypointCount.array[i];

    do{
        bool foundNextPost = false;
        for(int i = 0; !foundNextPost && i < WAYPOINT_TYPES; i += 1){
            if(waypointCount.array[preferences[currentPost][i]] > 0){
                waypointCount.array[preferences[currentPost][i]] -= 1;
                int diff = preferences[currentPost][i] - currentPost;
                if (diff <= 0) diff += 6;
                totalMovement += diff;
                currentPost = preferences[currentPost][i];
                foundNextPost = true;
            }
        }

        if(!foundNextPost)
            return -1;

        totalCount -= 1;
    } while(totalCount > 0);
    
    return totalMovement;
}

int main(int argc, char *argv[]){
	if(argc != 2){
		printf("Invalid number of arguments. Pass only puzzle input filename\n");
		return 1;
	}

	tIntArray data = readFile(argv[1]);

    if(data.length == -1){
        printf("Could not read file %s\n", argv[1]);
        return 1;
    }

    int totalMovement = calculateGreedyMovement(data);

    printf("Total movement %d\n", totalMovement);
    return 0;
}