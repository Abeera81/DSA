#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

bool compareWeight(Edge a, Edge b) {
    return a.w < b.w;
}

bool compareEdges(Edge a, Edge b) {
    if (a.u != b.u) return a.u < b.u;
    return a.v < b.v;
}

int findParent(int parent[], int x) {
    while (parent[x] != x) {
        x = parent[x];
    }
    return x;
}

int main() {
    int n = 6;
    vector<Edge> edges = {
        {0, 1, 4}, {0, 2, 4}, {1, 2, 2}, {2, 3, 3},
        {2, 5, 2}, {2, 4, 4}, {3, 4, 3}, {5, 4, 3}
    };

    vector<vector<pair<int, int>>> adj(n);
    for (int i = 0; i < edges.size(); i++) {
        adj[edges[i].u].push_back({edges[i].v, edges[i].w});
        adj[edges[i].v].push_back({edges[i].u, edges[i].w});
    }

    cout << "Adjacency list" << endl;
    for (int i = 0; i < n; i++) {
        cout << i << ": ";
        for (int j = 0; j < adj[i].size(); j++) {
            cout << "(" << adj[i][j].first << ", " << adj[i][j].second << ") ";
        }
        cout << endl;
    }

    vector<Edge> primEdges;
    int primCost = 0;
    bool inMST[6] = {false};
    int key[6];
    int from[6];
    for (int i = 0; i < n; i++) {
        key[i] = 1000000;
        from[i] = -1;
    }
    key[0] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!inMST[i] && (u == -1 || key[i] < key[u])) {
                u = i;
            }
        }
        inMST[u] = true;
        if (from[u] != -1) {
            primEdges.push_back({from[u], u, key[u]});
            primCost += key[u];
        }
        for (int j = 0; j < adj[u].size(); j++) {
            int v = adj[u][j].first;
            int w = adj[u][j].second;
            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                from[v] = u;
            }
        }
    }

    cout << endl << "Prim's edges" << endl;
    for (int i = 0; i < primEdges.size(); i++) {
        cout << primEdges[i].u << " - " << primEdges[i].v << " : " << primEdges[i].w << endl;
    }
    cout << "Prim's total cost: " << primCost << endl;

    vector<Edge> sorted = edges;
    stable_sort(sorted.begin(), sorted.end(), compareWeight);

    int parent[6];
    for (int i = 0; i < n; i++) {
        parent[i] = i;
    }

    vector<Edge> kruskalEdges;
    int kruskalCost = 0;
    for (int i = 0; i < sorted.size(); i++) {
        int a = findParent(parent, sorted[i].u);
        int b = findParent(parent, sorted[i].v);
        if (a != b) {
            parent[a] = b;
            kruskalEdges.push_back(sorted[i]);
            kruskalCost += sorted[i].w;
        }
    }

    cout << endl << "Kruskal's edges" << endl;
    for (int i = 0; i < kruskalEdges.size(); i++) {
        cout << kruskalEdges[i].u << " - " << kruskalEdges[i].v << " : " << kruskalEdges[i].w << endl;
    }
    cout << "Kruskal's total cost: " << kruskalCost << endl;

    cout << endl;
    if (primCost == kruskalCost) {
        cout << "MST cost is the same" << endl;
    } else {
        cout << "MST cost is different" << endl;
    }

    for (int i = 0; i < primEdges.size(); i++) {
        if (primEdges[i].u > primEdges[i].v) swap(primEdges[i].u, primEdges[i].v);
    }
    for (int i = 0; i < kruskalEdges.size(); i++) {
        if (kruskalEdges[i].u > kruskalEdges[i].v) swap(kruskalEdges[i].u, kruskalEdges[i].v);
    }
    sort(primEdges.begin(), primEdges.end(), compareEdges);
    sort(kruskalEdges.begin(), kruskalEdges.end(), compareEdges);

    bool same = true;
    for (int i = 0; i < primEdges.size(); i++) {
        if (primEdges[i].u != kruskalEdges[i].u || primEdges[i].v != kruskalEdges[i].v) {
            same = false;
        }
    }
    if (same) {
        cout << "Edge sets are identical" << endl;
    } else {
        cout << "Edge sets are different" << endl;
    }

    return 0;
}
