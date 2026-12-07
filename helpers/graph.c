#include "graph.h"
#include "sorted_vector.h"

int GetId(Node node){
    return node.id;
}

int get_or_add_node(Graph *graph, int id){
    int index = generic_binary_search((*graph), id, GetId);
    if(index == -1){
    Node node = {0};
        node.id = id;
        index = generic_sorted_vector_add((*graph), node, GetId);
    } 
    return index;
}

void add_edge_sorted(Graph *graph, int id1, int id2){
    int index1 = get_or_add_node(graph, id1);
    int index2 = get_or_add_node(graph, id2);
    if(binary_search(graph->array[index1].connectedTo, id2) == -1)
        sorted_vector_add(graph->array[index1].connectedTo, id2);
    if(binary_search(graph->array[index2].connectedTo, id1) == -1)
        sorted_vector_add(graph->array[index2].connectedTo, id1);
}

void add_edge(Graph *graph, int id1, int id2){
    if(id1 < id2){
        add_edge_sorted(graph, id1, id2);
    }
    else {
        add_edge_sorted(graph, id2, id1);
    }
}

int get_node_index(Graph graph, int id){
    return generic_binary_search(graph, id, GetId);
}

Vector(int) get_edges(Graph graph, int id){
    int index = generic_binary_search(graph, id, GetId);
    if(index == -1){
        Vector(int) result = {0};
        result.length == -1;
        return result;
    }
    return graph.array[index].connectedTo;
}

typedef struct __Graph_Bfs_Node__{
    int id;
    int distance;
} __Graph_Bfs_Node__;

DefineVector(__Graph_Bfs_Node__);

Vector(int) graph_bfs(Graph graph, Vector(int) initialNodes){
    // Indexed as graph, all distances to the initial Nodes
    Vector(int) result = {0};
    // We set all distances to unread -1
    for(int i = 0; i<graph.length; i++){
        vector_add(result, -1);
    }
    // We should use a queue but I'm just going to use a dynamic array and a pointer
    Vector(__Graph_Bfs_Node__) queue = {0};
    int queue_index = 0;
    // We set the initial nodes distance to 0
    for(int i = 0; i<initialNodes.length; i++){
        __Graph_Bfs_Node__ node;
        node.id = initialNodes.array[i];
        node.distance = 0;
        vector_add(queue, node);
    }
    while(queue_index < queue.length){
        __Graph_Bfs_Node__ top_node = queue.array[queue_index];
        int top_index = generic_binary_search(graph, top_node.id, GetId);
        if(result.array[top_index] == -1){
            result.array[top_index] = top_node.distance;
            Vector(int) connectedTo = graph.array[top_index].connectedTo;
            for(int i = 0; i<connectedTo.length; i++){
                __Graph_Bfs_Node__ node;
                node.id = connectedTo.array[i];
                node.distance = top_node.distance + 1;
                vector_add(queue, node);
            }
        }
        queue_index += 1;
    }   
    return result;
}

Vector(int) graph_bfs_unitary(Graph graph, int initialNode){
    Vector(int) initialNodes = {0};
    vector_add(initialNodes, initialNode);
    return graph_bfs(graph, initialNodes);
}