#include<stdio.h>
#include<string.h>

#define MAX_WIDTH 200
#define VERTEX_CHAR '#'
#define MAX_VERTICES 2000

typedef struct CharMap {
    char array[MAX_WIDTH][MAX_WIDTH];
    int width;
    int height;
} tCharMap;

typedef struct IntPair {
    int first;
    int second;
} tIntPair;

tIntPair substract(tIntPair a, tIntPair b){
    tIntPair result;
    result.first = a.first - b.first;
    result.second = a.second - b.second;
    return result;
}

tIntPair sum(tIntPair a, tIntPair b){
    tIntPair result;
    result.first = a.first + b.first;
    result.second = a.second + b.second;
    return result;
}

tIntPair rotate(tIntPair a){
    tIntPair result;
    result.first = - a.second;
    result.second = a.first;
    return result;
}

typedef struct IntPairVector {
    tIntPair array[MAX_VERTICES];
    int length;
} tIntPairVector;

tCharMap readFile(char *fileName){
	FILE *file;
	tCharMap result;
	result.width = 0;
    result.height = 0;

	file = fopen(fileName, "r");

	while(fscanf(file, "%s", &result.array[result.height]) != EOF){
		result.height += 1;
	}

    result.width = strlen(result.array[0]);

	fclose(file);
	return result;
}

tIntPairVector getAllVertices(tCharMap map){
    tIntPairVector result;
    result.length = 0;

    for(int i = 0; i<map.height; i+=1)
        for(int j = 0; j<map.width; j+=1){
            if(map.array[i][j] == VERTEX_CHAR){
                tIntPair pair;
                pair.first = i;
                pair.second = j;
                result.array[result.length] = pair;
                result.length += 1;
            }
        }

    return result;
}

int isVertex(tIntPair pair, tCharMap *map){
    if(pair.first < 0 || pair.first >= map->height)
        return 0;
    if(pair.second < 0 || pair.second >= map->width)
        return 0;
    if(map->array[pair.first][pair.second] != VERTEX_CHAR)
        return 0;
    return 1;
}

int countAllSquares(tCharMap *map, tIntPairVector *vertices){
    int result = 0;

    for(int i = 0; i<vertices->length -1; i+=1)
        for(int j = i+1; j<vertices->length; j+=1){
            if(vertices->array[i].first == vertices->array[j].first){
                // printf("Candiate found with coordinates %d,%d %d,%d\n", vertices->array[i].first, vertices->array[i].second, vertices->array[j].first, vertices->array[j].second);
                tIntPair diff = substract(vertices->array[i], vertices->array[j]);
                tIntPair orthogonal = rotate(diff);
                tIntPair firstVertex = sum(vertices->array[i], orthogonal);
                tIntPair secondVertex = sum(vertices->array[j], orthogonal);
                // printf("Candidates alternatives are %d,%d %d,%d\n", firstVertex.first, firstVertex.second, secondVertex.first, secondVertex.second);
                if(isVertex(firstVertex, map) == 1 && isVertex(secondVertex, map) == 1){
                    result += 1;

                    // printf("Square found with coordinates %d,%d %d,%d %d,%d %d,%d\n", vertices->array[i].first, vertices->array[i].second, vertices->array[j].first, vertices->array[j].second, firstVertex.first, firstVertex.second, secondVertex.first, secondVertex.second);
                }
            }   
        }

    return result;
}

int main(int argc, char *argv[]){
	if(argc != 2){
		printf("Invalid number of arguments. Pass only puzzle input filename\n");
		return 1;
	}

	tCharMap data = readFile(argv[1]);

    tIntPairVector vertices = getAllVertices(data);

    int result = countAllSquares(&data, &vertices);

    printf("Total squares: %d\n", result);
}