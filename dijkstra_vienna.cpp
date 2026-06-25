/*
 * File: dijkstra_vienna.cpp
 * Algorithm: Dijkstra's Shortest Path
 * What it does:
 * Finds the shortest distance from one source vertex to all other vertices
 * in a graph with non-negative edge weights.
 */

#include <algorithm>
#include <climits>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

const string cityNames[] = {
    "Vienna",
    "Bratislava",
    "Budapest",
    "Prague",
    "Ljubljana",
    "Zagreb"
};

using PathNode = pair<int, int>;
using Graph = vector<vector<PathNode>>;

// Adds an undirected road between two cities with its distance in kilometers.
void addEdge(Graph& graph, int from, int to, int distanceKm) {
    graph[from].push_back(make_pair(to, distanceKm));
    graph[to].push_back(make_pair(from, distanceKm));
}

// Runs Dijkstra's algorithm from the source city and returns all shortest distances.
vector<int> dijkstra(const Graph& graph, int source, vector<int>& parent) {
    int vertexCount = (int)graph.size();
    vector<int> distance(vertexCount, INT_MAX);
    parent.assign(vertexCount, -1);

    // The priority queue always expands the currently closest city first.
    priority_queue<PathNode, vector<PathNode>, greater<PathNode>> minHeap;

    distance[source] = 0;
    minHeap.push(make_pair(0, source));

    while (!minHeap.empty()) {
        int currentDistance = minHeap.top().first;
        int currentCity = minHeap.top().second;
        minHeap.pop();

        // Ignore outdated entries that are no longer optimal.
        if (currentDistance > distance[currentCity]) {
            continue;
        }

        for (int i = 0; i < (int)graph[currentCity].size(); i++) {
            int nextCity = graph[currentCity][i].first;
            int roadDistance = graph[currentCity][i].second;

            // Relax the edge if going through the current city gives a shorter path.
            if (distance[currentCity] + roadDistance < distance[nextCity]) {
                distance[nextCity] = distance[currentCity] + roadDistance;
                parent[nextCity] = currentCity;
                minHeap.push(make_pair(distance[nextCity], nextCity));
            }
        }
    }

    return distance;
}

// Reconstructs the shortest path by walking backward through the parent array.
string getPathAsString(const vector<int>& parent, int destination) {
    vector<int> path;

    for (int current = destination; current != -1; current = parent[current]) {
        path.push_back(current);
    }

    reverse(path.begin(), path.end());

    string result;

    for (int i = 0; i < (int)path.size(); i++) {
        if (i > 0) {
            result += " -> ";
        }

        result += cityNames[path[i]];
    }

    return result;
}

// Prints the main title of the program.
void printTitle() {
    cout << endl;
    cout << "=============================================================" << endl;
    cout << "          DIJKSTRA SHORTEST PATH FINDER" << endl;
    cout << "          Start City: Vienna" << endl;
    cout << "=============================================================" << endl;
    cout << endl;
}

// Prints the header of one scenario table.
void printScenarioHeader(const string& title, const string& description) {
    cout << endl;
    cout << "-------------------------------------------------------------" << endl;
    cout << title << endl;
    cout << description << endl;
    cout << "-------------------------------------------------------------" << endl;
    cout << left << setw(15) << "Destination"
         << setw(15) << "Distance"
         << "Shortest Path" << endl;
    cout << "-------------------------------------------------------------" << endl;
}

// Prints the shortest distance and the path to every destination city.
void printTable(const vector<int>& distance, const vector<int>& parent, int source) {
    for (int i = 0; i < (int)distance.size(); i++) {
        if (i == source) {
            continue;
        }

        cout << left << setw(15) << cityNames[i];

        if (distance[i] == INT_MAX) {
            cout << setw(15) << "Not reachable" << "-" << endl;
        } else {
            string distanceText = to_string(distance[i]) + " km";
            cout << setw(15) << distanceText << getPathAsString(parent, i) << endl;
        }
    }

    cout << "-------------------------------------------------------------" << endl;
}

// Compares both scenarios and highlights which shortest distances changed.
void printComparison(const vector<int>& distanceScenario1,
                     const vector<int>& distanceScenario2,
                     int source) {
    cout << endl;
    cout << "=============================================================" << endl;
    cout << "                 COMPARISON OF BOTH SCENARIOS" << endl;
    cout << "=============================================================" << endl;

    cout << left << setw(15) << "Destination"
         << setw(18) << "Scenario 1"
         << setw(18) << "Scenario 2"
         << "Changed?" << endl;
    cout << "-------------------------------------------------------------" << endl;

    for (int i = 0; i < (int)distanceScenario1.size(); i++) {
        if (i == source) {
            continue;
        }

        string scenario1 = to_string(distanceScenario1[i]) + " km";
        string scenario2 = to_string(distanceScenario2[i]) + " km";
        string changed = (distanceScenario1[i] == distanceScenario2[i]) ? "No" : "YES";

        cout << left << setw(15) << cityNames[i]
             << setw(18) << scenario1
             << setw(18) << scenario2
             << changed << endl;
    }

    cout << "-------------------------------------------------------------" << endl;
    cout << endl;
    cout << "Key observation:" << endl;
    cout << "In Scenario 2, the direct Vienna -> Budapest road was changed" << endl;
    cout << "from 243 km to 450 km because of simulated roadworks." << endl;
    cout << "The algorithm found a better alternative route:" << endl;
    cout << "Vienna -> Bratislava -> Budapest = 67 + 200 = 267 km" << endl;
    cout << endl;
}

int main() {
    const int numCities = 6;
    const int source = 0;

    printTitle();

    // Scenario 1 uses the original road distances between the capitals.
    Graph scenario1Graph(numCities);
    addEdge(scenario1Graph, 0, 1, 67);
    addEdge(scenario1Graph, 0, 2, 243);
    addEdge(scenario1Graph, 0, 3, 295);
    addEdge(scenario1Graph, 0, 4, 360);
    addEdge(scenario1Graph, 1, 2, 200);
    addEdge(scenario1Graph, 1, 3, 328);
    addEdge(scenario1Graph, 2, 5, 343);
    addEdge(scenario1Graph, 4, 5, 140);

    vector<int> parentScenario1;
    vector<int> distanceScenario1 = dijkstra(scenario1Graph, source, parentScenario1);

    printScenarioHeader(
        "SCENARIO 1: Normal Road Distances",
        "All distances are normal approximate road distances."
    );
    printTable(distanceScenario1, parentScenario1, source);

    // Scenario 2 increases one road distance to simulate roadworks.
    Graph scenario2Graph(numCities);
    addEdge(scenario2Graph, 0, 1, 67);
    addEdge(scenario2Graph, 0, 2, 450);
    addEdge(scenario2Graph, 0, 3, 295);
    addEdge(scenario2Graph, 0, 4, 360);
    addEdge(scenario2Graph, 1, 2, 200);
    addEdge(scenario2Graph, 1, 3, 328);
    addEdge(scenario2Graph, 2, 5, 343);
    addEdge(scenario2Graph, 4, 5, 140);

    vector<int> parentScenario2;
    vector<int> distanceScenario2 = dijkstra(scenario2Graph, source, parentScenario2);

    printScenarioHeader(
        "SCENARIO 2: Roadwork on Vienna-Budapest Route",
        "The direct Vienna-Budapest distance is adjusted from 243 km to 450 km."
    );
    printTable(distanceScenario2, parentScenario2, source);

    printComparison(distanceScenario1, distanceScenario2, source);

    cout << "Program finished successfully." << endl;

    return 0;
}
