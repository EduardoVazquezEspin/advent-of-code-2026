#include<stdio.h>
#include"../helpers/vector.h"
#include "../helpers/graph.h"

#define MAX_LINE_LENGTH 200

Graph readFile(char *fileName){
	FILE *file;
	Graph result = {0};
    char input[MAX_LINE_LENGTH];

	file = fopen(fileName, "r");

    if(file == NULL)
        return result;

	while(fscanf(file, "%s", input) != EOF){
        int from, bytes_now;
        if(sscanf(input, "%d%n", &from, &bytes_now) != 1){
            result.length == 0;
            return result;
        }
        int bytes_consumed = bytes_now;
        sscanf(input + bytes_consumed, "-%n", &bytes_now);
        bytes_consumed += bytes_now;
        int to;
        sscanf(input + bytes_consumed, "%d%n", &to, &bytes_now);
        add_edge(&result, from, to);
        bytes_consumed += bytes_now;
        while(sscanf(input + bytes_consumed, ",%d%n", &to, &bytes_now) == 1){
            add_edge(&result, from, to);
            bytes_consumed += bytes_now;
        }
	}

	fclose(file);
	return result;
}

Vector(int) find_corners(Graph graph){
    Vector(int) result = {0};
    for(int i = 0; i<graph.length; i++){
        if(graph.array[i].connectedTo.length == 2){
            vector_add(result, graph.array[i].id);
        }
    }
    return result;            
}

int main(int argc, char *argv[]){
	if(argc != 2){
		printf("Invalid number of arguments. Pass only puzzle input filename\n");
		return 1;
	}

	Graph graph = readFile(argv[1]);
    if(graph.length == 0){
        printf("Invalid file name %s\n", argv[1]);
        return 1;
    }

    Vector(int) cornerIds = find_corners(graph);
    Vector(int) distances = graph_bfs(graph, cornerIds);
    int maxIndex;
    int maxDistance = -1;
    for(int i = 0; i<distances.length; i++){
        if(distances.array[i] > maxDistance){
            maxDistance = distances.array[i];
            maxIndex = i;
        }
    }
    printf("Center is node %d\n", graph.array[maxIndex].id);

    return 0;
}