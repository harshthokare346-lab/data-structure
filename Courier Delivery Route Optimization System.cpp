#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int INF = 1e9;

struct RouteEdge {
    int to;
    int cost; // distance or delivery cost
};

// ---------------- 1. BFS Reachability Traversal ----------------
void bfsReachable(int start, const vector<vector<RouteEdge>>& adj, const vector<string>& centers) {
    int n = adj.size();
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "Reachable locations from " << centers[start] << " (BFS): ";
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        cout << centers[curr] << " ";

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

// ---------------- 2. DFS Reachability Traversal ----------------
void dfsUtil(int curr, const vector<vector<RouteEdge>>& adj, const vector<string>& centers, vector<bool>& visited) {
    visited[curr] = true;
    cout << centers[curr] << " ";

    for (int i = 0; i < (int)adj[curr].size(); i++) {
        int next = adj[curr][i].to;
        if (!visited[next]) {
            dfsUtil(next, adj, centers, visited);
        }
    }
}

void dfsReachable(int start, const vector<vector<RouteEdge>>& adj, const vector<string>& centers) {
    vector<bool> visited(adj.size(), false);
    cout << "Reachable locations from " << centers[start] << " (DFS): ";
    dfsUtil(start, adj, centers, visited);
    cout << "\n";
}

// ---------------- 3. Dijkstra's Shortest Delivery Route ----------------
void shortestDeliveryRoute(int src, int dest, const vector<vector<RouteEdge>>& adj, const vector<string>& centers) {
    int n = adj.size();
    vector<int> dist(n, INF);
    vector<int> parent(n, -1);

    // Min-heap storing {cost/distance, location_index}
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
            int w = adj[u][i].cost;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[dest] == INF) {
        cout << "No delivery route from " << centers[src] << " to " << centers[dest] << "\n";
        return;
    }

    vector<int> path;
    for (int curr = dest; curr != -1; curr = parent[curr]) {
        path.push_back(curr);
    }

    cout << "Shortest route (" << centers[src] << " -> " << centers[dest] << ") cost/km: " << dist[dest] << "\n";
    cout << "Path: ";
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << centers[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n";
}

// ---------------- 4. Prim's Minimum-Cost Transportation Network ----------------
void minCostNetwork(const vector<vector<RouteEdge>>& adj, const vector<string>& centers) {
    int n = adj.size();
    vector<int> key(n, INF);
    vector<int> parent(n, -1);
    vector<bool> inMST(n, false);

    // Min-heap storing {edge_cost, location_index}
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
            int w = adj[u][i].cost;

            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
                pq.push({key[v], v});
            }
        }
    }

    int totalCost = 0;
    cout << "\nMinimum-Cost Transportation Network (Prim's MST):\n";
    for (int i = 1; i < n; i++) {
        if (parent[i] != -1) {
            cout << centers[parent[i]] << " -- " << centers[i] << " (Cost: " << key[i] << ")\n";
            totalCost += key[i];
        }
    }
    cout << "Total Minimum Network Cost: " << totalCost << "\n";
}

int main() {
    // Warehouses and Delivery Centers (Vertices)
    vector<string> centers = {
        "Central_Warehouse", // 0
        "North_Hub",         // 1
        "East_Center",       // 2
        "South_Center",      // 3
        "West_Depot"         // 4
    };

    int n = centers.size();
    vector<vector<RouteEdge>> adj(n);

    auto addRoute = [&](int u, int v, int cost) {
        adj[u].push_back({v, cost});
        adj[v].push_back({u, cost});
    };

    addRoute(0, 1, 12);
    addRoute(0, 2, 8);
    addRoute(1, 2, 6);
    addRoute(1, 4, 15);
    addRoute(2, 3, 9);
    addRoute(3, 4, 7);

    // 1. Reachable delivery locations
    bfsReachable(0, adj, centers);
    dfsReachable(0, adj, centers);

    cout << "\n";
    // 2. Shortest delivery route between two centers
    shortestDeliveryRoute(0, 4, adj, centers);

    // 3. Minimum-cost network connecting all hubs/centers
    minCostNetwork(adj, centers);

    return 0;
}