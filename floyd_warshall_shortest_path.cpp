/*
 * File: floyd_warshall_shortest_path.cpp
 * Algorithm: Floyd-Warshall Shortest Paths
 * What it does:
 * Computes the shortest path between every pair of vertices by checking
 * whether an intermediate vertex creates a better route.
 */

#include <iostream>
#include <vector>

using namespace std;

const int INF = 99999;

int main() {
    const int vertices = 4;

    // dist[i][j] stores the distance from vertex i to vertex j.
    vector<vector<int>> dist = {
        {0,   5,   INF, 10},
        {INF, 0,   3,   INF},
        {INF, INF, 0,   1},
        {INF, INF, INF, 0}
    };

    // Try every vertex as an intermediate stop on the path from i to j.
    for (int intermediate = 0; intermediate < vertices; intermediate++) {
        for (int from = 0; from < vertices; from++) {
            for (int to = 0; to < vertices; to++) {
                if (dist[from][intermediate] != INF &&
                    dist[intermediate][to] != INF &&
                    dist[from][intermediate] + dist[intermediate][to] < dist[from][to]) {
                    dist[from][to] = dist[from][intermediate] + dist[intermediate][to];
                }
            }
        }
    }

    cout << "Shortest distances between all pairs of vertices:" << endl;

    for (int from = 0; from < vertices; from++) {
        for (int to = 0; to < vertices; to++) {
            if (dist[from][to] == INF) {
                cout << "INF ";
            } else {
                cout << dist[from][to] << " ";
            }
        }

        cout << endl;
    }

    return 0;
}
