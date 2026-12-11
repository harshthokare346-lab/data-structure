#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int INF = 1e9;

struct Edge {
    int to;
    int weight;
};

// ---------------- 1. BFS Traversal ----------------
void bfs(int start, const vector<vector<Edge>>& adj, const vector<string>& names) {
    int n = adj.size();
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS from " << names[start] << ": ";
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        cout << names[curr] << " ";

        for (int i = 0; i < (int)adj[curr].size(); i++) {
            int next = adj[curr][i].to;
            if (!visited[next]) {
                visited[next] = true;
                q.push(next);
            }
        }
    }
    cout << "\n";
}

// ---------------- 2. DFS Traversal ----------------
void dfsUtil(int curr, const vector<vector<Edge>>& adj, const vector<string>& names, vector<bool>& visited) {
    visited[curr] = true;
    cout << names[curr] << " ";

    for (int i = 0; i < (int)adj[curr].size(); i++) {
        int next = adj[curr][i].to;
        if (!visited[next]) {
            dfsUtil(next, adj, names, visited);
        }
    }
}

void dfs(int start, const vector<vector<Edge>>& adj, const vector<string>& names) {
    vector<bool> visited(adj.size(), false);
    cout << "DFS from " << names[start] << ": ";
    dfsUtil(start, adj, names, visited);
    cout << "\n";
}

// ---------------- 3. Dijkstra's Shortest Path (Greedy) ----------------
void dijkstra(int src, int dest, const vector<vector<Edge>>& adj, const vector<string>& names) {
    int n = adj.size();
    vector<int> dist(n, INF);
    vector<int> parent(n, -1);

    // Min-heap storing {distance, vertex}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i].to;
            int w = adj[u][i].weight;

            // Greedy relaxation step
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[dest] == INF) {
        cout << "No path from " << names[src] << " to " << names[dest] << "\n";
        return;
    }

    // Reconstruct path
    vector<int> path;
    for (int curr = dest; curr != -1; curr = parent[curr]) {
        path.push_back(curr);
    }

    cout << "Shortest distance (" << names[src] << " -> " << names[dest] << "): " << dist[dest] << "\n";
    cout << "Path: ";
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << names[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n";
}

// ---------------- 4. Prim's Minimum Spanning Tree (Greedy) ----------------
void primMST(const vector<vector<Edge>>& adj, const vector<string>& names) {
    int n = adj.size();
    vector<int> key(n, INF);
    vector<int> parent(n, -1);
    vector<bool> inMST(n, false);

    // Min-heap storing {edge_weight, vertex}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    key[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;

        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i].to;
            int w = adj[u][i].weight;

            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
                pq.push({key[v], v});
            }
        }
    }

    int totalCost = 0;
    cout << "\nMinimum-Cost Road Network (Prim's MST):\n";
    for (int i = 1; i < n; i++) {
        if (parent[i] != -1) {
            cout << names[parent[i]] << " -- " << names[i] << " (Cost: " << key[i] << ")\n";
            totalCost += key[i];
        }
    }
    cout << "Total Minimum Cost: " << totalCost << "\n";
}

// ---------------- 5. Merge Sort on Road Weights (Divide & Conquer) ----------------
void mergeArrays(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2; // Divide
    mergeSort(arr, left, mid);           // Conquer left
    mergeSort(arr, mid + 1, right);      // Conquer right
    mergeArrays(arr, left, mid, right);  // Combine
}

int main() {
    // Locations (Vertices)
    vector<string> locations = {
        "Station",    // 0
        "Market",     // 1
        "Hospital",   // 2
        "University", // 3
        "TechPark"    // 4
    };

    int n = locations.size();
    vector<vector<Edge>> adj(n);

    // Helper lambda to add an undirected road with distance/cost
    auto addRoad = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };

    addRoad(0, 1, 4);
    addRoad(0, 2, 2);
    addRoad(1, 2, 5);
    addRoad(1, 3, 10);
    addRoad(2, 4, 3);
    addRoad(4, 3, 4);

    // Traversals
    bfs(0, adj, locations);
    dfs(0, adj, locations);

    cout << "\n";
    // Shortest path between two locations
    dijkstra(0, 3, adj, locations);

    // Minimum-cost road network connecting all locations
    primMST(adj, locations);

    // Divide & Conquer example: sorting road weights
    vector<int> roadCosts = {4, 2, 5, 10, 3, 4};
    mergeSort(roadCosts, 0, roadCosts.size() - 1);

    cout << "\nSorted Road Costs (Merge Sort - Divide & Conquer): ";
    for (int x : roadCosts) cout << x << " ";
    cout << "\n";

    return 0;
}