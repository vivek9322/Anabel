#include <iostream>
#include <vector>
#include <queue>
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

    void parallelBFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        
        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int size = q.size();

            // Process one level at a time 
            #pragma omp parallel for
            for (int i = 0; i < size; i++) {
                int node = -1;
                
                // Critical section for thread-safe queue access 
                #pragma omp critical 
                {
                    if (!q.empty()) {
                        node = q.front();
                        q.pop();
                        cout << node << " ";
                    }
                }

                // If a valid node was popped, explore its neighbors
                if (node != -1) {
                    for (int neighbor : adj[node]) {
                        if (!visited[neighbor]) {
                            // Critical section to prevent multiple threads 
                            // from pushing the same neighbor
                            #pragma omp critical 
                            {
                                if (!visited[neighbor]) { // Double-check inside critical section
                                    visited[neighbor] = true;
                                    q.push(neighbor);
                                }
                            }
                        }
                    }
                }
            }
        }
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
    
    cout << "Parallel BFS Traversal: ";
    g.parallelBFS(start);
    
    return 0;
}

/*
 g++ -fopenmp pBfs.cpp -o pBfs
 ./pBfs
 
6
5
0 1
0 2
1 3
1 4
2 5
0
*/