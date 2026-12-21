#include <iostream>
#include <queue>
#include <string>
using namespace std;

const int V = 7;
const string names[V] = {
    "The University of Haripur",
    "DHQ Hospital Haripur",
    "Committee Chowk",
    "Haripur Hazara Railway Station",
    "Sabzi Mandi Haripur",
    "Haripur Main Bazaar",
    "Municipal Library Haripur"
};

struct Edge {
    int to;
    double weight;
    Edge* next;
    Edge(int v, double w) : to(v), weight(w), next(nullptr) {}
};

class Graph {
    Edge* head[V];
    void addOneWay(int u, int v, double w) {
        Edge* e = new Edge(v, w);
        if (!head[u]) head[u] = e;
        else {
            Edge* p = head[u];
            while (p->next) p = p->next;
            p->next = e;
        }
    }
public:
    Graph() { for (int i = 0; i < V; ++i) head[i] = nullptr; }
    void addUndirected(int u, int v, double w) {
        addOneWay(u, v, w); addOneWay(v, u, w);
    }
    void display() const {
        cout << "\nWeighted adjacency list (km):\n";
        for (int i = 0; i < V; ++i) {
            cout << i << " (" << names[i] << "): ";
            for (Edge* e = head[i]; e; e = e->next)
                cout << e->to << " [" << e->weight << " km] -> ";
            cout << "NULL\n";
        }
    }
    void bfs(int start) const {
        bool visited[V] = {};
        queue<int> q;
        visited[start] = true; q.push(start);
        cout << "BFS from " << start << ": ";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << u << ' ';
            for (Edge* e = head[u]; e; e = e->next)
                if (!visited[e->to]) {
                    visited[e->to] = true; q.push(e->to);
                }
        }
        cout << '\n';
    }
    void dfsVisit(int u, bool visited[]) const {
        visited[u] = true; cout << u << ' ';
        for (Edge* e = head[u]; e; e = e->next)
            if (!visited[e->to]) dfsVisit(e->to, visited);
    }
    void dfs(int start) const {
        bool visited[V] = {};
        cout << "DFS from " << start << ": ";
        dfsVisit(start, visited);
        cout << '\n';
    }
    ~Graph() {
        for (int i = 0; i < V; ++i)
            while (head[i]) {
                Edge* t = head[i]; head[i] = head[i]->next; delete t;
            }
    }
};

int main() {
    cout << "DSA ASSIGNMENT 4 - PART 3\n";
    cout << "Enter the verified Google Maps driving distances in km.\n";
    cout << "Enter 0 only if a proposed road connection is not valid; otherwise use its measured distance.\n";
    Graph g;
    const int edges[][2] = {
        {0,1},{0,2},{0,4},{1,2},{1,4},{2,3},
        {2,5},{2,6},{3,5},{4,5},{5,6}
    };
    for (int i = 0; i < 11; ++i) {
        double km;
        cout << "Distance " << edges[i][0] << " - " << edges[i][1] << " (km): ";
        cin >> km;
        if (km > 0) g.addUndirected(edges[i][0], edges[i][1], km);
    }
    g.display();
    cout << "\nStart vertex 2 = " << names[2] << '\n';
    g.bfs(2);
    g.dfs(2);
    return 0;
}
