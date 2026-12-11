#include<stdio.h>
#include<string.h>
#include "../helpers/sorted_vector.h"

#define MAX_LINE_LENGTH 200
#define MAX_NAME_LENGTH 30
#define TARGET_NAME "SHOVEL"

typedef struct Pair{
    int x;
    int y;
} Pair;

typedef enum NodeType{
    AT,
    FROM,
    BETWEEN
} NodeType;

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    NodeType type;
    Pair position;
    Pair from;
    int hasBeenProcessed;
    char **references;
    unsigned long hash;
} Node;

DefineVector(Node);

unsigned long hash(char *str)
{
    unsigned long hash = 5381;
    int c;

    while (c = *str++)
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash;
}

unsigned long hash_node(Node node){
    return hash(node.name);
}

unsigned long get_hash(Node node){
    return node.hash;
}

Vector(Node) readFile(char *fileName){
	FILE *file;
	Vector(Node) result = {0};
    char input[MAX_LINE_LENGTH];
    char name[MAX_NAME_LENGTH];
    char reference1[MAX_NAME_LENGTH];
    char reference2[MAX_NAME_LENGTH];
    int x;
    int y;

	file = fopen(fileName, "r");

    if(file == NULL)
        return result;

	while(fgets(input, sizeof input, file) != NULL){
        if(sscanf(input, "%s is at %d,%d", name, &x, &y) == 3){
            Pair position = {.x = x, .y = y};
            Node node = {.position = position, .type = AT, .hasBeenProcessed = 1};
            strcpy(node.name, name);
            node.hash = hash_node(node);
            generic_sorted_vector_add(result, node, get_hash);
        } else if (sscanf(input, "%s is %d,%d from %s", name, &x, &y, reference1) == 4){
            Pair from = {.x = x, .y = y};
            Node node = {.from = from, .type = FROM, .hasBeenProcessed = 0};
            strcpy(node.name, name);
            node.references = malloc(sizeof(*reference1));
            node.references[0] = malloc(sizeof(*reference1));
            strcpy(node.references[0], reference1);
            node.hash = hash_node(node);
            generic_sorted_vector_add(result, node, get_hash);
        } else if (sscanf(input, "%s is between %s and %s", name, reference1, reference2) == 3){
            Node node = {.type = BETWEEN, .hasBeenProcessed = 0};
            strcpy(node.name, name);
            node.references = malloc(sizeof(*reference1)+sizeof(*reference2));
            node.references[0] = malloc(sizeof(*reference1));
            node.references[1] = malloc(sizeof(*reference1));
            strcpy(node.references[0], reference1);
            strcpy(node.references[1], reference2);
            node.hash = hash_node(node);
            generic_sorted_vector_add(result, node, get_hash);
        } else {
            printf("Could not parse line %s\n", input);
            Vector(Node) empty = {0};
            return empty;
        }
	}

	fclose(file);
	return result;
}

Pair process_target(char *targetname, Vector(Node) nodes){
    unsigned long hashed = hash(targetname);
    int target_index = generic_binary_search(nodes, hash(targetname), get_hash);
    Vector(int) stack_to_process = {0};
    vector_add(stack_to_process, target_index);
    while(stack_to_process.length > 0){
        Node top = nodes.array[stack_to_process.array[stack_to_process.length -1]];
        if(top.type == FROM){
            int reference_index = generic_binary_search(nodes, hash(top.references[0]), get_hash);
            Node reference = nodes.array[reference_index];
            if(reference.hasBeenProcessed){
                nodes.array[stack_to_process.array[stack_to_process.length -1]].hasBeenProcessed = 1;
                nodes.array[stack_to_process.array[stack_to_process.length -1]].position.x = top.from.x + reference.position.x;
                nodes.array[stack_to_process.array[stack_to_process.length -1]].position.y = top.from.y + reference.position.y;
                stack_to_process.length -= 1;
            } else {
                vector_add(stack_to_process, reference_index);
            }
        } else {
            int reference1_index = generic_binary_search(nodes, hash(top.references[0]), get_hash);
            int reference2_index = generic_binary_search(nodes, hash(top.references[1]), get_hash);
            Node reference1 = nodes.array[reference1_index];
            Node reference2 = nodes.array[reference2_index];
            if(reference1.hasBeenProcessed && reference2.hasBeenProcessed){
                nodes.array[stack_to_process.array[stack_to_process.length -1]].hasBeenProcessed = 1;
                nodes.array[stack_to_process.array[stack_to_process.length -1]].position.x = (reference1.position.x + reference2.position.x)/2;
                nodes.array[stack_to_process.array[stack_to_process.length -1]].position.y = (reference1.position.y + reference2.position.y)/2;
                stack_to_process.length -= 1;
            } else {
                if(!reference1.hasBeenProcessed){
                    vector_add(stack_to_process, reference1_index);
                }
                if(!reference2.hasBeenProcessed){
                    vector_add(stack_to_process, reference2_index);
                }
            }
        }
    }
    return nodes.array[target_index].position;
}

int main(int argc, char *argv[]){
	if(argc != 2){
		printf("Invalid number of arguments. Pass only puzzle input filename\n");
		return 1;
	}

	Vector(Node) nodes = readFile(argv[1]);
    if(nodes.length == 0){
        printf("Invalid file name %s\n", argv[1]);
        return 1;
    }

    Pair target_position = process_target(TARGET_NAME, nodes);

    printf("Target %s can be found at position %d,%d\n", TARGET_NAME, target_position.x, target_position.y);

    return 0;
}