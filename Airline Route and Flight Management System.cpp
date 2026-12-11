#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const int INF = 1e9;

struct FlightEdge {
    int to;
    int cost; // distance or ticket/operating cost
};

struct Route {
    int u;
    int v;
    int cost;
};

// ---------------- 1. BFS Traversal ----------------
void bfs(int start, const vector<vector<FlightEdge>>& adj, const vector<string>& airports) {
    int n = adj.size();
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS from " << airports[start] << ": ";
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        cout << airports[curr] << " ";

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
void dfsUtil(int curr, const vector<vector<FlightEdge>>& adj, const vector<string>& airports, vector<bool>& visited) {
    visited[curr] = true;
    cout << airports[curr] << " ";

    for (int i = 0; i < (int)adj[curr].size(); i++) {
        int next = adj[curr][i].to;
        if (!visited[next]) {
            dfsUtil(next, adj, airports, visited);
        }
    }
}

void dfs(int start, const vector<vector<FlightEdge>>& adj, const vector<string>& airports) {
    vector<bool> visited(adj.size(), false);
    cout << "DFS from " << airports[start] << ": ";
    dfsUtil(start, adj, airports, visited);
    cout << "\n";
}

// ---------------- 3. Dijkstra's Shortest Route (Greedy) ----------------
void dijkstra(int src, int dest, const vector<vector<FlightEdge>>& adj, const vector<string>& airports) {
    int n = adj.size();
    vector<int> dist(n, INF);
    vector<int> parent(n, -1);

    // Min-heap storing {total_cost, airport_index}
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

            // Greedy step: update if a cheaper/shorter route is found
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[dest] == INF) {
        cout << "No route from " << airports[src] << " to " << airports[dest] << "\n";
        return;
    }

    vector<int> path;
    for (int curr = dest; curr != -1; curr = parent[curr]) {
        path.push_back(curr);
    }

    cout << "Shortest route (" << airports[src] << " -> " << airports[dest] << ") cost/dist: " << dist[dest] << "\n";
    cout << "Route: ";
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << airports[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n";
}

// ---------------- 4. Kruskal's Minimum-Cost Network (Greedy + DSU) ----------------
int findParent(int x, vector<int>& parent) {
    if (parent[x] == x) return x;
    return parent[x] = findParent(parent[x], parent);
}

void uniteSets(int a, int b, vector<int>& parent, vector<int>& rankArr) {
    a = findParent(a, parent);
    b = findParent(b, parent);
    if (a == b) return;
    if (rankArr[a] < rankArr[b]) swap(a, b);
    parent[b] = a;
    if (rankArr[a] == rankArr[b]) rankArr[a]++;
}

bool compareRoutes(const Route& a, const Route& b) {
    return a.cost < b.cost;
}

void kruskalMST(int n, const vector<Route>& routes, const vector<string>& airports) {
    vector<Route> sortedRoutes = routes;
    sort(sortedRoutes.begin(), sortedRoutes.end(), compareRoutes);

    vector<int> parent(n), rankArr(n, 0);
    for (int i = 0; i < n; i++) parent[i] = i;

    int totalCost = 0;
    int edgesUsed = 0;

    cout << "\nMinimum-Cost Flight Network (Kruskal's MST):\n";
    for (int i = 0; i < (int)sortedRoutes.size(); i++) {
        int u = sortedRoutes[i].u;
        int v = sortedRoutes[i].v;
        int c = sortedRoutes[i].cost;

        if (findParent(u, parent) != findParent(v, parent)) {
            uniteSets(u, v, parent, rankArr);
            cout << airports[u] << " -- " << airports[v] << " (Cost: " << c << ")\n";
            totalCost += c;
            edgesUsed++;
            if (edgesUsed == n - 1) break;
        }
    }
    cout << "Total Minimum Network Cost: " << totalCost << "\n";
}

// ---------------- 5. Merge Sort on Flight Costs (Divide & Conquer) ----------------
void mergeCosts(vector<int>& arr, int left, int mid, int right) {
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
    mergeSort(arr, left, mid);           // Conquer
    mergeSort(arr, mid + 1, right);
    mergeCosts(arr, left, mid, right);   // Combine
}

int main() {
    // Airports (Vertices)
    vector<string> airports = {
        "PNQ", // 0 - Pune
        "DEL", // 1 - Delhi
        "BLR", // 2 - Bengaluru
        "HYD", // 3 - Hyderabad
        "MAA"  // 4 - Chennai
    };

    int n = airports.size();
    vector<vector<FlightEdge>> adj(n);
    vector<Route> routes;

    auto addFlight = [&](int u, int v, int cost) {
        adj[u].push_back({v, cost});
        adj[v].push_back({u, cost});
        routes.push_back({u, v, cost});
    };

    addFlight(0, 1, 5500);
    addFlight(0, 2, 3200);
    addFlight(1, 3, 4800);
    addFlight(2, 3, 2900);
    addFlight(2, 4, 2500);
    addFlight(3, 4, 3100);

    // Explore connected airports
    bfs(0, adj, airports);
    dfs(0, adj, airports);

    cout << "\n";
    // Shortest route between two airports
    dijkstra(0, 4, adj, airports);

    // Minimum-cost flight network connecting all airports
    kruskalMST(n, routes, airports);

    // Divide & Conquer: sorting flight route costs
    vector<int> flightCosts = {5500, 3200, 4800, 2900, 2500, 3100};
    mergeSort(flightCosts, 0, flightCosts.size() - 1);

    cout << "\nSorted Flight Costs (Merge Sort - Divide & Conquer): ";
    for (int c : flightCosts) cout << c << " ";
    cout << "\n";

    return 0;
}