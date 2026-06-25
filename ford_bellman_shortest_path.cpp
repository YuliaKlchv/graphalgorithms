/*
 * File: ford_bellman_shortest_path.cpp
 * Algorithm: Bellman-Ford Shortest Path
 * What it does:
 * Finds the shortest path from one source vertex to all other vertices,
 * even when some edges have negative weights.
 */

#include <climits>
#include <iostream>
#include <vector>

using namespace std;

struct Edge {
    int source;
    int destination;
    int weight;
};

int main() {
    const int vertices = 5;
    const int source = 0;

    // Edge list representation of the directed weighted graph.
    vector<Edge> edges = {
        {0, 1, 6},
        {0, 2, 7},
        {1, 2, 8},
        {1, 3, 5},
        {1, 4, -4},
        {2, 3, -3},
        {3, 1, -2},
        {4, 3, 7}
    };

    // distance[i] stores the best known distance from the source to vertex i.
    vector<int> distance(vertices, INT_MAX);
    distance[source] = 0;

    // Relax every edge V - 1 times to propagate shortest paths.
    for (int iteration = 1; iteration <= vertices - 1; iteration++) {
        for (const Edge& edge : edges) {
            int from = edge.source;
            int to = edge.destination;
            int weight = edge.weight;

            if (distance[from] != INT_MAX && distance[from] + weight < distance[to]) {
                distance[to] = distance[from] + weight;
            }
        }
    }

    // One more pass detects whether a negative cycle still improves a path.
    for (const Edge& edge : edges) {
        int from = edge.source;
        int to = edge.destination;
        int weight = edge.weight;

        if (distance[from] != INT_MAX && distance[from] + weight < distance[to]) {
            cout << "Negative weight cycle detected." << endl;
            return 0;
        }
    }

    cout << "Shortest distances from source vertex " << source << ":" << endl;

    for (int vertex = 0; vertex < vertices; vertex++) {
        cout << "Vertex " << vertex << " = " << distance[vertex] << endl;
    }

    return 0;
}
