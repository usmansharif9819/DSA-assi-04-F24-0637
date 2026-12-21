#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int V = 7;
const int MAXE = 30;
const double INF = numeric_limits<double>::infinity();
const string names[V] = {
    "The University of Haripur", "DHQ Hospital Haripur",
    "Committee Chowk", "Haripur Hazara Railway Station",
    "Sabzi Mandi Haripur", "Haripur Main Bazaar",
    "Municipal Library Haripur"
};

struct Edge { int to; double weight; int next; };
struct HeapItem { double distance; int vertex; };

class MinHeap {
    HeapItem a[500];
    int size;
    bool lessItem(const HeapItem& x, const HeapItem& y) {
        if (x.distance != y.distance) return x.distance < y.distance;
        return x.vertex < y.vertex;
    }
public:
    MinHeap() : size(0) {}
    bool empty() const { return size == 0; }
    void insert(double d, int v) {
        if (size >= 500) return;
        int i = size++;
        a[i] = {d, v};
        while (i > 0) {
            int p = (i - 1) / 2;
            if (!lessItem(a[i], a[p])) break;
            HeapItem t = a[i]; a[i] = a[p]; a[p] = t; i = p;
        }
    }
    HeapItem extractMin() {
        HeapItem result = a[0];
        a[0] = a[--size];
        int i = 0;
        while (true) {
            int l = 2*i+1, r = 2*i+2, best = i;
            if (l < size && lessItem(a[l], a[best])) best = l;
            if (r < size && lessItem(a[r], a[best])) best = r;
            if (best == i) break;
            HeapItem t = a[i]; a[i] = a[best]; a[best] = t; i = best;
        }
        return result;
    }
    void display() const {
        cout << "Heap entries: ";
        for (int i = 0; i < size; ++i)
            cout << "(" << a[i].distance << ", " << a[i].vertex << ") ";
        cout << '\n';
    }
};

class Graph {
    Edge edges[2*MAXE];
    int head[V], count;
public:
    Graph() : count(0) { for (int i=0;i<V;++i) head[i]=-1; }
    void addDirected(int u,int v,double w) {
        edges[count] = {v,w,head[u]}; head[u]=count++;
    }
    void addUndirected(int u,int v,double w) {
        addDirected(u,v,w); addDirected(v,u,w);
    }
    void dijkstra(int start, int destination) const {
        double dist[V]; int parent[V];
        bool settled[V] = {};
        for (int i=0;i<V;++i) { dist[i]=INF; parent[i]=-1; }
        MinHeap heap;
        dist[start]=0; heap.insert(0,start);
        while (!heap.empty()) {
            HeapItem item=heap.extractMin();
            int u=item.vertex;
            if (item.distance > dist[u] || settled[u]) continue;
            settled[u]=true;
            for (int e=head[u]; e!=-1; e=edges[e].next) {
                int v=edges[e].to;
                double nd=dist[u]+edges[e].weight;
                if (nd < dist[v]) {
                    dist[v]=nd; parent[v]=u; heap.insert(nd,v);
                }
            }
        }
        cout << "\nShortest distances from vertex " << start << ":\n";
        for (int i=0;i<V;++i) {
            cout << i << " (" << names[i] << "): ";
            if (dist[i] == INF) cout << "UNREACHABLE";
            else cout << dist[i] << " km";
            cout << " | predecessor: " << parent[i] << '\n';
        }
        cout << "\nShortest path " << start << " to " << destination << ": ";
        if (dist[destination] == INF) {
            cout << "No path exists.\n"; return;
        }
        int path[V], n=0;
        for (int v=destination; v!=-1 && n<V; v=parent[v]) path[n++]=v;
        for (int i=n-1;i>=0;--i) {
            cout << path[i];
            if (i) cout << " -> ";
        }
        cout << "\nTotal distance: " << dist[destination] << " km\n";
    }
};

int main() {
    cout << "DSA ASSIGNMENT 4 - PART 4\n";
    cout << "Enter the SAME verified road distances used in Part 3.\n";
    Graph g;
    const int pairs[][2]={{0,1},{0,2},{0,4},{1,2},{1,4},{2,3},
                          {2,5},{2,6},{3,5},{4,5},{5,6}};
    for (int i=0;i<11;++i) {
        double km;
        cout << "Distance " << pairs[i][0] << " - " << pairs[i][1] << " (km): ";
        cin >> km;
        if (km>0) g.addUndirected(pairs[i][0],pairs[i][1],km);
    }
    cout << "\nStart: 2 (Committee Chowk), destination: 5 (Haripur Main Bazaar)\n";
    g.dijkstra(2,5);
    return 0;
}
