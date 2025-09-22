#include <iostream>
#include <vector>
#include <set>
#include <limits>
using namespace std;

const int INF = numeric_limits<int>::max();

// Function to print the shortest path using parent array
void printPath(vector<int>& parent, int node) {
    if (node == -1) return;
    printPath(parent, parent[node]);
    cout << node << " ";
}

// Dijkstra's algorithm using set for priority queue
void dijkstra(int start, int end, vector<vector<pair<int,int>>>& graph) {
    int n = graph.size();
    vector<int> dist(n, INF);
    vector<int> parent(n, -1);
    dist[start] = 0;

    // Set stores {distance, vertex} for fast min extraction
    set<pair<int,int>> activeNodes;
    activeNodes.insert({0, start});

    while (!activeNodes.empty()) {
        int u = activeNodes.begin()->second;
        activeNodes.erase(activeNodes.begin());

        for (auto edge : graph[u]) {
            int v = edge.first;
            int weight = edge.second;
            if (dist[u] + weight < dist[v]) {
                // Remove old distance if present
                if (dist[v] != INF)
                    activeNodes.erase({dist[v], v});
                dist[v] = dist[u] + weight;
                parent[v] = u;
                activeNodes.insert({dist[v], v});
            }
        }
    }

    if (dist[end] == INF) {
        cout << "No path exists from " << start << " to " << end << endl;
        return;
    }

    cout << "Shortest path cost: " << dist[end] << endl;
    cout << "Path: ";
    printPath(parent, end);
    cout << endl;
}

int main() {
    int n = 5; // Number of nodes
    vector<vector<pair<int,int>>> graph(n);

    // Unique graph structure
    graph[0] = {{1, 2}, {2, 4}};
    graph[1] = {{2, 1}, {3, 7}};
    graph[2] = {{4, 3}};
    graph[3] = {{4, 1}};
    graph[4] = {}; // End node

    int startNode, endNode;
    cout << "Enter start node (0-" << n-1 << "): ";
    cin >> startNode;
    cout << "Enter end node (0-" << n-1 << "): ";
    cin >> endNode;

    dijkstra(startNode, endNode, graph);

    return 0;
}
