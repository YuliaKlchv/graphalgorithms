/*
 * File: prim_mst.cpp
 * Algorithm: Prim's Minimum Spanning Tree (MST)
 * What it does:
 * Builds a minimum spanning tree by always choosing the cheapest edge
 * that connects the current tree to a new vertex.
 */

#include <iostream>
#include <queue>
#include <vector>

using namespace std;

using Edge = pair<int, int>;
using Graph = vector<vector<Edge>>;

int main() {
    const int vertices = 5;

    // Adjacency list: each pair stores {neighbor, edgeWeight}.
    Graph graph(vertices);

    graph[0].push_back({1, 2});
    graph[1].push_back({0, 2});

    graph[0].push_back({3, 6});
    graph[3].push_back({0, 6});

    graph[1].push_back({2, 3});
    graph[2].push_back({1, 3});

    graph[1].push_back({3, 8});
    graph[3].push_back({1, 8});

    graph[1].push_back({4, 5});
    graph[4].push_back({1, 5});

    graph[2].push_back({4, 7});
    graph[4].push_back({2, 7});

    graph[3].push_back({4, 9});
    graph[4].push_back({3, 9});

    // Tracks whether a vertex is already included in the MST.
    vector<bool> visited(vertices, false);

    // The min-heap stores {edgeWeight, vertex}.
    priority_queue<Edge, vector<Edge>, greater<Edge>> minHeap;
    minHeap.push({0, 0});

    int totalWeight = 0;

    cout << "Edges selected by Prim's Algorithm:" << endl;

    while (!minHeap.empty()) {
        int currentWeight = minHeap.top().first;
        int currentVertex = minHeap.top().second;
        minHeap.pop();

        // Skip the vertex if it has already been added to the MST.
        if (visited[currentVertex]) {
            continue;
        }

        visited[currentVertex] = true;
        totalWeight += currentWeight;

        cout << "Vertex " << currentVertex
             << " added with edge weight "
             << currentWeight << endl;

        // Push all outgoing edges to unvisited neighbors.
        for (const Edge& edge : graph[currentVertex]) {
            int nextVertex = edge.first;
            int nextWeight = edge.second;

            if (!visited[nextVertex]) {
                minHeap.push({nextWeight, nextVertex});
            }
        }
    }

    cout << "Total weight of MST = " << totalWeight << endl;

    return 0;
}
