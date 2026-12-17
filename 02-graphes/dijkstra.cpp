#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

// Structure to represent an edge
struct Edge {
    int to;
    int weight;
};

// Graph representation (directed)
class Graph {
public:
    Graph(int vertices) : vertices(vertices) {
        adjList.resize(vertices);
    }

    void addEdge(int from, int to, int weight) {
        adjList[from].push_back({to, weight});
    }

    const vector<Edge>& getEdges(int vertex) const {
        return adjList[vertex];
    }

    int getVertexCount() const {
        return vertices;
    }

    bool hasNegativeEdge() const {
        for (const auto& neighbors : adjList)
            for (const auto& edge : neighbors)
                if (edge.weight < 0)
                    return true;
        return false;
    }

private:
    int vertices;
    vector<vector<Edge>> adjList;
};

// Dijkstra algorithm (shortest path from src)
void dijkstra(const Graph& graph, int src) {
    if (graph.hasNegativeEdge()) {
        cout << "Negative edge detected. Dijkstra cannot be applied.\n";
        return;
    }

    int V = graph.getVertexCount();
    vector<int> dist(V, numeric_limits<int>::max());
    vector<int> parent(V, -1);

    dist[src] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& edge : graph.getEdges(u)) {
            int v = edge.to;
            int w = edge.weight;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    // Print shortest distance A → E (0 → 4)
    cout << "Shortest distance from A to E: " << dist[4] << "\n";

    // Reconstruct path
    vector<int> path;
    for (int v = 4; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    cout << "Shortest path: ";
    for (int v : path)
        cout << char('A' + v) << " ";
    cout << "\n";
}

int main() {
    Graph graph(5);  // A=0, B=1, C=2, D=3, E=4

    // Correct edges (exactly as in the exercise)
    graph.addEdge(0, 1, 8);  // A → B
    graph.addEdge(0, 3, 7);  // A → D
    graph.addEdge(1, 2, 13);  // B → C
    graph.addEdge(1, 4, 9); //   B->E
    graph.addEdge(3, 2, 12);  // D → C
    graph.addEdge(2, 4, 7);   // C → E

    dijkstra(graph, 0);  // Start from A

    return 0;
}
