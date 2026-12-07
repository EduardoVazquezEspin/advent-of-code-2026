#include "vector.h"

#ifndef GRAPH
#define GRAPH

typedef struct Node{
    int id;
    Vector(int) connectedTo;
} Node;

DefineVector(Node);

typedef Vector(Node) Graph;

void add_edge(Graph *graph, int id1, int id2);

int get_node_index(Graph graph, int id);

Vector(int) get_edges(Graph graph, int id);

Vector(int) graph_bfs(Graph graph, Vector(int) initialNodes);

Vector(int) graph_bfs_unitary(Graph graph, int initialNode);

#endif