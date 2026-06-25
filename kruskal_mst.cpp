/*
 * File: kruskal_mst.cpp
 * Algorithm: Kruskal's Minimum Spanning Tree (MST)
 * What it does:
 * Sorts all edges by weight and adds the cheapest valid edge each time,
 * while avoiding cycles with a disjoint-set structure.
 */

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct Edge {
    int from;
    int to;
    int weight;
};

// Disjoint Set Union keeps track of which vertices are already connected.
class DSU {
private:
    vector<int> parent;

public:
    explicit DSU(int size) {
        parent.resize(size);

        for (int i = 0; i < size; i++) {
            parent[i] = i;
        }
    }

    // Finds the representative of the set that contains x.
    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    // Merges two sets; returns false if both vertices are already connected.
    bool unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        parent[rootB] = rootA;
        return true;
    }
};

int main() {
    const int vertices = 5;

    vector<Edge> edges = {
        {0, 1, 2},
        {0, 3, 6},
        {1, 2, 3},
        {1, 3, 8},
        {1, 4, 5},
        {2, 4, 7},
        {3, 4, 9}
    };

    sort(edges.begin(), edges.end(), [](const Edge& left, const Edge& right) {
        return left.weight < right.weight;
    });

    DSU dsu(vertices);
    int totalWeight = 0;

    cout << "Edges in the Minimum Spanning Tree:" << endl;

    for (const Edge& edge : edges) {
        // Add the edge only if it connects two different components.
        if (dsu.unite(edge.from, edge.to)) {
            cout << edge.from << " - " << edge.to
                 << " : " << edge.weight << endl;

            totalWeight += edge.weight;
        }
    }

    cout << "Total weight of MST = " << totalWeight << endl;

    return 0;
}
