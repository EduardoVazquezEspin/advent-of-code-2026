#include<stdio.h>
#include"../helpers/vector.h"
#include"../helpers/sorted_vector.h"
#include "../helpers/graph.h"

#define MAX_LINE_LENGTH 200

#define LIGHT_1_COOR {.x = 47, .y = 30} 
#define LIGHT_2_COOR {.x = 29, .y = 59} 
#define LIGHT_3_COOR {.x = 56, .y = 35} 
#define TARGET_ID 2026

/* TESTING 
#define LIGHT_1_COOR {.x = 11, .y = 20} 
#define LIGHT_2_COOR {.x = 10, .y = 22} 
#define LIGHT_3_COOR {.x = 12, .y = 20} 
#define TARGET_ID 7
*/

typedef struct Pair{
    int x;
    int y;
} Pair;

DefineVector(Pair);

int are_equal(Pair pair1, Pair pair2){
    return pair1.x == pair2.x && pair1.y == pair2.y;
}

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

Vector(Pair) get_all_vertices_at_distance(Pair origin, int distance){
    Vector(Pair) result = {0};
    for(int i = 0; i<distance; i++){
        Pair pair = {.x = origin.x + i, .y = origin.y + distance -i};
        vector_add(result, pair);
    }
    for(int i = 0; i<distance; i++){
        Pair pair = {.x = origin.x + distance -i, .y = origin.y - i};
        vector_add(result, pair);
    }
    for(int i = 0; i<distance; i++){
        Pair pair = {.x = origin.x - i, .y = origin.y - distance + i};
        vector_add(result, pair);
    }
    for(int i = 0; i<distance; i++){
        Pair pair = {.x = origin.x - distance + i, .y = origin.y + i};
        vector_add(result, pair);
    }
    return result;
}

typedef struct TriangulateParam{
    int id;
    Pair position;
    Vector(int) distances;
} TriangulateParam;

DefineVector(TriangulateParam);

Vector(Pair) triangulate_position(Graph graph, int id, Vector(TriangulateParam) params){
    int target_index = get_node_index(graph, id);
    TriangulateParam firstParam = params.array[0];
    Vector(Pair) result = get_all_vertices_at_distance(firstParam.position, firstParam.distances.array[target_index]);
    for(int i = 1; i<params.length; i++){
        TriangulateParam param = params.array[i];
        Vector(Pair) candidates = get_all_vertices_at_distance(param.position, param.distances.array[target_index]);
        Vector(Pair) intersection = {0};
        for(int index1 = 0; index1 < result.length; index1++){ 
            for(int index2 = 0; index2 < candidates.length; index2++){ 
                if(are_equal(result.array[index1], candidates.array[index2])){ 
                    vector_add(intersection, result.array[index1]);
                } 
            } 
        } 
        result = intersection;
        if(result.length == 0){
            return result;
        }
    }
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

    int target_index = get_node_index(graph, TARGET_ID);

    TriangulateParam param1 = {
        .id = 1,
        .position = LIGHT_1_COOR,
        .distances = graph_bfs_unitary(graph, 1)
    };
    TriangulateParam param2 = {
        .id = 2,
        .position = LIGHT_2_COOR,
        .distances = graph_bfs_unitary(graph, 2)
    };
    TriangulateParam param3 = {
        .id = 3,
        .position = LIGHT_3_COOR,
        .distances = graph_bfs_unitary(graph, 3)
    };
    Vector(TriangulateParam) params = {0};
    vector_add(params, param1);
    vector_add(params, param2);
    vector_add(params, param3);

    for(int i = 4; i<100; i++){
        Vector(Pair) cornerPosition = triangulate_position(graph, i, params);
        if (cornerPosition.length == 1){
            printf("Found coordinates for cell %d\n", i);
            TriangulateParam paramCorner = {
                .id = i,
                .position = cornerPosition.array[0],
                .distances = graph_bfs_unitary(graph, i)
            };
            vector_add(params, paramCorner);
        }
        else {
            printf("Failed to find coordinates for cell %d\n", i);
        }
    }

    Vector(Pair) result = triangulate_position(graph, TARGET_ID, params);

    if(result.length != 1){
        printf("Failed to find coordinates. Found %d potential solutions\n", (int) result.length);
        for(int i = 0; i<result.length; i++)
            printf("  %d,%d\n", result.array[i].x, result.array[i].y);
    } else {
        printf("Solution coordinates %d,%d\n", result.array[0].x, result.array[0].y);
    }

    return 0;
}