#include <iostream>
#include <string>
using namespace std;

const int V = 6;
const string courses[V] = {
    "Programming Fundamentals",
    "Object-Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Software Engineering"
};

class DirectedGraph {
    bool adj[V][V];
public:
    DirectedGraph() {
        for (int i=0;i<V;++i)
            for (int j=0;j<V;++j) adj[i][j]=false;
    }
    void addEdge(int u,int v) { adj[u][v]=true; }
    bool kahnTopologicalSort() const {
        int indegree[V]={0};
        for (int u=0;u<V;++u)
            for (int v=0;v<V;++v)
                if (adj[u][v]) ++indegree[v];

        int q[V], front=0, rear=0;
        for (int i=0;i<V;++i)
            if (indegree[i]==0) q[rear++]=i;

        int processed=0;
        cout << "Topological order: ";
        while (front<rear) {
            int u=q[front++];
            cout << courses[u];
            ++processed;
            for (int v=0;v<V;++v) {
                if (adj[u][v]) {
                    --indegree[v];
                    if (indegree[v]==0) q[rear++]=v;
                }
            }
            if (front<rear) cout << " -> ";
        }
        cout << '\n';
        if (processed<V) {
            cout << "Cycle detected: only " << processed << " of " << V
                 << " vertices were processed. No valid topological ordering.\n";
            return false;
        }
        cout << "No cycle detected. All courses are ordered.\n";
        return true;
    }
};

int main() {
    cout << "DSA ASSIGNMENT 4 - PART 5\n";
    DirectedGraph graph;
    graph.addEdge(0,1);
    graph.addEdge(0,2);
    graph.addEdge(1,2);
    graph.addEdge(2,3);
    graph.addEdge(2,4);
    graph.addEdge(3,5);
    graph.addEdge(4,5);

    cout << "\nOriginal dependency graph:\n";
    graph.kahnTopologicalSort();

    cout << "\nCycle test: adding reverse edge 1 -> 0 to existing 0 -> 1.\n";
    graph.addEdge(1,0);
    graph.kahnTopologicalSort();
    return 0;
}
