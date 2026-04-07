#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

public:
    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u); // undirected
    }

    // 🔹 DFS Application: Find all connected people
    void DFSUtil(int v, vector<bool> &visited) {
        visited[v] = true;
        cout << v << " ";

        for (int neighbor : adj[v]) {
            if (!visited[neighbor]) {
                DFSUtil(neighbor, visited);
            }
        }
    }

    void findConnectedComponents() {
        vector<bool> visited(V, false);

        cout << "\nConnected Components (Friend Groups):\n";
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                cout << "Group: ";
                DFSUtil(i, visited);
                cout << endl;
            }
        }
    }

    // 🔹 BFS Application: Shortest distance from source
    void shortestPath(int start) {
        vector<bool> visited(V, false);
        vector<int> distance(V, -1);
        queue<int> q;

        visited[start] = true;
        distance[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            for (int neighbor : adj[v]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    distance[neighbor] = distance[v] + 1;
                    q.push(neighbor);
                }
            }
        }

        cout << "\nShortest distance from node " << start << ":\n";
        for (int i = 0; i < V; i++) {
            cout << "To " << i << " = " << distance[i] << endl;
        }
    }
};

int main() {
    int V = 6;
    Graph g(V);

    // Example friend connections
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(4, 5); // separate group

    // 🔹 DFS Application
    g.findConnectedComponents();

    // 🔹 BFS Application
    g.shortestPath(0);

    return 0;
}