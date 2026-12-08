/*
 * Author: Laraib Fatima
 * CMS ID: 542052
 * Course: CS-250: Data Structures and Algorithms
 * Task 1: Finds and compares the  MST of a weighted graph using Prim's and Kruskal's algorithms.
 */
#include <iostream>
using namespace std;

struct AdjNode {
    int dest;
    int weight;
    AdjNode* next;
};
struct Edge {
    int u;
    int v;
    int weight;
};

void addEdge(AdjNode** adjList, int u, int v, int w) {
    adjList[u] = new AdjNode{v, w, adjList[u]};
    adjList[v] = new AdjNode{u, w, adjList[v]};
}

int findParent(int* parent, int i) {
    if (parent[i] == i)
        return i;
    return parent[i] = findParent(parent, parent[i]);
}

void unionSets(int* parent, int* rankArr, int x, int y) {
    int rootX = findParent(parent, x);
    int rootY = findParent(parent, y);
    if (rootX != rootY) {
        if (rankArr[rootX] < rankArr[rootY]) {
            parent[rootX] = rootY;
        } else if (rankArr[rootX] > rankArr[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootY] = rootX;
            rankArr[rootX]++;
        }
    }
}

void sortEdges(Edge* edges, int E) {
    for (int i = 0; i < E - 1; i++) {
        for (int j = 0; j < E - i - 1; j++) {
            if (edges[j].weight > edges[j + 1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }
}

void normalizeEdge(Edge& e) {
    if (e.u > e.v) {
        int temp = e.u;
        e.u = e.v;
        e.v = temp;
    }
}

bool areEdgeSetsIdentical(Edge* mst1, Edge* mst2, int count) {
    for (int i = 0; i < count; i++) {
        normalizeEdge(mst1[i]);
        normalizeEdge(mst2[i]);
    }
    for (int i = 0; i < count; i++) {
        bool found = false;
        for (int j = 0; j < count; j++) {
            if (mst1[i].u == mst2[j].u &&
                mst1[i].v == mst2[j].v &&
                mst1[i].weight == mst2[j].weight) {
                found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}

int main() {
    int N, E;
    cout << "Enter number of vertices (N): ";
    cin >> N;
    cout << "Enter number of edges (E): ";
    cin >> E;
    if (N <= 0 || E < N - 1) {
        cout << "Invalid graph parameters for a connected graph." << endl;
        return 1;
    }
    AdjNode** adjList = new AdjNode*[N];
    for (int i = 0; i < N; i++) {
        adjList[i] = nullptr;
    }
    Edge* allEdges = new Edge[E];
    cout << "\nEnter edges in format (u v weight) using 0-based indexing (0 to " << N - 1 << "):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cout << "Edge " << i + 1 << ": ";
        cin >> u >> v >> w;
        addEdge(adjList, u, v, w);
        allEdges[i] = {u, v, w};
    }

    // 1. PRIM'S ALGORITHM 
    int* key = new int[N];
    int* parent = new int[N];
    bool* inMST = new bool[N];

    for (int i = 0; i < N; i++) {
        key[i] = -1;
        parent[i] = -1;
        inMST[i] = false;
    }
    key[0] = 0;
    Edge* primMST = new Edge[N - 1];
    int primEdgeCount = 0;
    int primTotalCost = 0;
    for (int count = 0; count < N; count++) {
        int u = -1;
        for (int v = 0; v < N; v++) {
            if (!inMST[v] && key[v] != -1) {
                if (u == -1 || key[v] < key[u]) {
                    u = v;
                }
            }
        }

        if (u == -1) break;
        inMST[u] = true;
        if (parent[u] != -1) {
            primMST[primEdgeCount++] = {parent[u], u, key[u]};
            primTotalCost += key[u];
        }

        AdjNode* curr = adjList[u];
        while (curr != nullptr) {
            int v = curr->dest;
            int weight = curr->weight;
            if (!inMST[v] && (key[v] == -1 || weight < key[v])) {
                parent[v] = u;
                key[v] = weight;
            }
            curr = curr->next;
        }
    }

    cout << "\n... Prim's Algorithm MST ...\n";
    cout << "Edges selected (in order):\n";
    for (int i = 0; i < primEdgeCount; i++) {
        cout << primMST[i].u << " -- " << primMST[i].v << "  (Weight: " << primMST[i].weight << ")\n";
    }
    cout << "Total Cost From Prim's: " << primTotalCost << "\n";

    // 2. KRUSKAL'S ALGORITHM
    sortEdges(allEdges, E);
    int* dsuParent = new int[N];
    int* dsuRank = new int[N];
    for (int i = 0; i < N; i++) {
        dsuParent[i] = i;
        dsuRank[i] = 0;
    }
    Edge* kruskalMST = new Edge[N - 1];
    int kruskalEdgeCount = 0;
    int kruskalTotalCost = 0;
    for (int i = 0; i < E && kruskalEdgeCount < N - 1; i++) {
        int u = allEdges[i].u;
        int v = allEdges[i].v;
        int w = allEdges[i].weight;
        int setU = findParent(dsuParent, u);
        int setV = findParent(dsuParent, v);
        if (setU != setV) {
            kruskalMST[kruskalEdgeCount++] = {u, v, w};
            kruskalTotalCost += w;
            unionSets(dsuParent, dsuRank, setU, setV);
        }
    }

    cout << "\n... Kruskal's Algorithm MST ...\n";
    cout << "Edges selected (in order):\n";
    for (int i = 0; i < kruskalEdgeCount; i++) {
        cout << kruskalMST[i].u << " -- " << kruskalMST[i].v << "  (Weight: " << kruskalMST[i].weight << ")\n";
    }
    cout << "Total Cost From Kruskal's: " << kruskalTotalCost << "\n";

    // 3. COMPARISON
    cout << "\n... Comparison ...\n";
    if (primTotalCost == kruskalTotalCost) {
        cout << "1. MST Cost Match: YES (Both equal " << primTotalCost << ")\n";
    } else {
        cout << "1. MST Cost Match: NO\n";
    }

    if (primEdgeCount == kruskalEdgeCount && areEdgeSetsIdentical(primMST, kruskalMST, primEdgeCount)) {
        cout << "2. Edge Sets Identical: YES \n";
    } else {
        cout << "2. Edge Sets Identical: NO \n";
    }

    for (int i = 0; i < N; i++) {
        AdjNode* curr = adjList[i];
        while (curr != nullptr) {
            AdjNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
    delete[] adjList;
    delete[] allEdges;
    delete[] key;
    delete[] parent;
    delete[] inMST;
    delete[] primMST;
    delete[] dsuParent;
    delete[] dsuRank;
    delete[] kruskalMST;
    return 0;
}