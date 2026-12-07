#include <stdio.h>
#include "test.h"
#include "../helpers/vector.h"
#include "../helpers/graph.h"

int Graph_Works_As_Expected(){
    Graph graph = {0};
    add_edge(&graph, 2, 3);
    add_edge(&graph, 2, 4);
    add_edge(&graph, 2, 5);
    add_edge(&graph, 3, 5);

    assert(get_edges(graph, 2).length == 3);
    assert(get_edges(graph, 3).length == 2);
    assert(get_edges(graph, 4).length == 1);
    assert(get_edges(graph, 5).length == 2);

    assert(get_node_index(graph, 2) == 0);
    assert(get_node_index(graph, 3) == 1);
    assert(get_node_index(graph, 4) == 2);
    assert(get_node_index(graph, 5) == 3);

    return 0;
}

int Graph_BFS_Works_As_Expected(){
    Graph graph = {0};
    add_edge(&graph, 2, 3);
    add_edge(&graph, 2, 4);
    add_edge(&graph, 2, 5);
    add_edge(&graph, 3, 5);

    Vector(int) initialNodes = {0};
    vector_add(initialNodes, 4);
    Vector(int) distances = graph_bfs(graph, initialNodes);

    assert(distances.array[get_node_index(graph, 2)] == 1);
    assert(distances.array[get_node_index(graph, 3)] == 2);
    assert(distances.array[get_node_index(graph, 4)] == 0);
    assert(distances.array[get_node_index(graph, 5)] == 2);

    return 0;
}

int main(){
    test(Graph_Works_As_Expected, "Graph_Works_As_Expected");
    test(Graph_BFS_Works_As_Expected, "Graph_BFS_Works_As_Expected");

    return 0;
}