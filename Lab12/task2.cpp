#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<vector<int>> adj;

void dfs(int u, vector<bool>& visited) {
    visited[u] = true;
    cout << u << " ";
    for (int v : adj[u])
        if (!visited[v]) dfs(v, visited);
}

void bfs(int start) {
    vector<bool> visited(adj.size(), false);
    queue<int> q;
    visited[start] = true;
    q.push(start);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";
        for (int v : adj[u])
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
    }
}

int main() {
    int n, e;
    cout << "Enter number of vertices and edges: ";
    cin >> n >> e;
    adj.resize(n);

    cout << "Enter each edge (u v):" << endl;
    for (int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;
        if (u < 0 || u >= n || v < 0 || v >= n) {
            cout << "Invalid edge, try again." << endl;
            i--;
            continue;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << "\nAdjacency List:" << endl;
    for (int i = 0; i < n; i++) {
        cout << i << " -> ";
        for (int v : adj[i]) cout << v << " ";
        cout << endl;
    }

    int start;
    do {
        cout << "\nEnter starting vertex: ";
        cin >> start;
    } while (start < 0 || start >= n);

    cout << "BFS order: ";
    bfs(start);
    cout << "\nDFS order: ";
    vector<bool> visited(n, false);
    dfs(start, visited);
    cout << endl;
    return 0;
}
