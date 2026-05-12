#include <iostream>
#include <vector>
#include <omp.h>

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
        adj[v].push_back(u); // undirected graph
    }

    void parallelDFSUtil(int node, vector<bool>& visited) {
        // Critical section to prevent jumbled console output
        #pragma omp critical
        cout << node << " ";

        // Explore neighbors in parallel
        #pragma omp parallel for
        for (int i = 0; i < adj[node].size(); i++) {
            int neighbor = adj[node][i];
            bool should_visit = false;

            // Critical section for thread-safe access to the visited array
            #pragma omp critical
            {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    should_visit = true;
                }
            }

            // If this thread claimed the neighbor, recurse into it
            if (should_visit) {
                parallelDFSUtil(neighbor, visited);
            }
        }
    }

    void parallelDFS(int start) {
        vector<bool> visited(V, false);
        visited[start] = true; // Mark start node as visited before recursion
        parallelDFSUtil(start, visited);
        cout << endl;
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    
    cout << "Enter number of edges: ";
    cin >> E;
    
    Graph g(V);
    
    cout << "Enter edges (u v):\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }
    
    int start;
    cout << "Enter starting vertex: ";
    cin >> start;
    
    cout << "Parallel DFS Traversal: ";
    g.parallelDFS(start);
    
    return 0;
} 
/*
 g++ -fopenmp pBfs.cpp -o pDfs
 ./pDfs
Sample Input:
7
6
0 1
0 2
1 3
1 4
2 5
2 6
0 

*/