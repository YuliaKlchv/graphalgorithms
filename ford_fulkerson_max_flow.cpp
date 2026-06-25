/*
 * File: ford_fulkerson_max_flow.cpp
 * Algorithm: Ford-Fulkerson Maximum Flow
 * What it does:
 * Repeatedly finds an augmenting path from the source to the sink and sends
 * as much additional flow as possible through that path.
 */

#include <climits>
#include <iostream>
#include <vector>

using namespace std;

using CapacityMatrix = vector<vector<int>>;

// DFS searches one augmenting path in the residual graph.
bool dfs(CapacityMatrix& residual,
         vector<bool>& visited,
         int current,
         int sink,
         int& flow) {
    if (current == sink) {
        return true;
    }

    visited[current] = true;

    for (int next = 0; next < (int)residual.size(); next++) {
        if (!visited[next] && residual[current][next] > 0) {
            int newFlow = min(flow, residual[current][next]);

            if (dfs(residual, visited, next, sink, newFlow)) {
                // Update forward and backward residual capacities.
                residual[current][next] -= newFlow;
                residual[next][current] += newFlow;
                flow = newFlow;
                return true;
            }
        }
    }

    return false;
}

// Repeats DFS until no more augmenting paths are available.
int fordFulkerson(CapacityMatrix capacity, int source, int sink) {
    CapacityMatrix residual = capacity;
    int maxFlow = 0;

    while (true) {
        vector<bool> visited(capacity.size(), false);
        int flow = INT_MAX;

        if (!dfs(residual, visited, source, sink, flow)) {
            break;
        }

        maxFlow += flow;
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

    cout << "Maximum Flow = " << fordFulkerson(capacity, source, sink) << endl;

    return 0;
}
