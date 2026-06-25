/*
 * File: edmonds_karp_max_flow.cpp
 * Algorithm: Edmonds-Karp Maximum Flow
 * What it does:
 * Solves the maximum-flow problem by using BFS to repeatedly find the
 * shortest augmenting path in the residual graph.
 */

#include <climits>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

using CapacityMatrix = vector<vector<int>>;

// BFS finds an augmenting path and stores it in the parent array.
bool bfs(CapacityMatrix& residual, int source, int sink, vector<int>& parent) {
    int vertexCount = (int)residual.size();
    vector<bool> visited(vertexCount, false);
    queue<int> q;

    q.push(source);
    visited[source] = true;
    parent[source] = -1;

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        for (int next = 0; next < vertexCount; next++) {
            if (!visited[next] && residual[current][next] > 0) {
                parent[next] = current;
                visited[next] = true;

                if (next == sink) {
                    return true;
                }

                q.push(next);
            }
        }
    }

    return false;
}

// Repeats BFS until the sink cannot be reached anymore.
int edmondsKarp(CapacityMatrix capacity, int source, int sink) {
    int vertexCount = (int)capacity.size();
    CapacityMatrix residual = capacity;
    vector<int> parent(vertexCount);
    int maxFlow = 0;

    while (bfs(residual, source, sink, parent)) {
        int pathFlow = INT_MAX;

        // Find the bottleneck capacity along the discovered path.
        for (int current = sink; current != source; current = parent[current]) {
            int previous = parent[current];
            pathFlow = min(pathFlow, residual[previous][current]);
        }

        // Update residual capacities in both directions.
        for (int current = sink; current != source; current = parent[current]) {
            int previous = parent[current];
            residual[previous][current] -= pathFlow;
            residual[current][previous] += pathFlow;
        }

        maxFlow += pathFlow;
    }

    return maxFlow;
}

int main() {
    // capacity[u][v] is the capacity of the directed edge u -> v.
    CapacityMatrix capacity = {
        {0, 16, 13, 0, 0, 0},
        {0, 0, 10, 12, 0, 0},
        {0, 4, 0, 0, 14, 0},
        {0, 0, 9, 0, 0, 20},
        {0, 0, 0, 7, 0, 4},
        {0, 0, 0, 0, 0, 0}
    };

    const int source = 0;
    const int sink = 5;

    cout << "Maximum Flow = " << edmondsKarp(capacity, source, sink) << endl;

    return 0;
}
