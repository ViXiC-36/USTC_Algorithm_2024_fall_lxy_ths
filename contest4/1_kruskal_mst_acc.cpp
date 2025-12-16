/*
 * Input:
 * The first line contains two integers N and M, representing the number of vertices and edges, respectively.
 * The next M lines each contain three integers u, v, and w, representing an edge between vertex u and vertex v with weight w.
 *
 * Output:
 * The total weight of the Minimum Spanning Tree (MST). If the graph is not connected, it outputs -1.
 *
 * Purpose:
 * This program calculates the minimum total weight of edges required to connect all vertices in a graph,
 * which is the weight of the Minimum Spanning Tree.
 *
 * Algorithm:
 * Kruskal's Algorithm for Minimum Spanning Tree (MST).
 *
 * Brief Explanation:
 * Kruskal's algorithm is a greedy algorithm that finds an MST for a weighted undirected graph.
 * It works as follows:
 * 1. Create a list of all edges in the graph.
 * 2. Sort the edges in non-decreasing order of their weights.
 * 3. Initialize the MST with no edges.
 * 4. Iterate through the sorted edges. For each edge, if adding it to the MST does not form a cycle, add it.
 * 5. A Union-Find data structure is used to efficiently detect cycles. Each vertex is initially in its own set.
 *    When an edge (u, v) is considered, if u and v are already in the same set (checked by the `find` operation),
 *    adding the edge would form a cycle. Otherwise, the edge is added, and the sets of u and v are merged (the `union` operation).
 * 6. The algorithm terminates when V-1 edges have been added to the MST (where V is the number of vertices),
 *    or when all edges have been considered.
 */
#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;
using namespace std;

struct Edge{
    int fra, til, dist;
};

class UnionFind{
    private:
        vector<int> parent;
        vector<int> rank;
    public:
        UnionFind(int size) : parent(size + 1), rank(size + 1, 0){
            for (int i = 0; i <= size; i++){
                parent[i] = i;
            }
        }

        int find(int x){
            if (parent[x] != x){
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }

        bool union_(int x, int y){
            int rootX = find(x);
            int rootY = find(y);
            if (rootX == rootY){
                return false;
            }
            if (rank[rootX] < rank[rootY]){
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
            return true;
        }
};

int main(){
    int M, N;
    cin >> N >> M;
    vector<Edge> edges(M);
    for (int i = 0; i < M; i++){
        cin >> edges[i].fra >> edges[i].til >> edges[i].dist;
    }

    sort(edges.begin(), edges.end(), [&](Edge &a, Edge &b) -> bool {
        if (a.dist != b.dist){
            return a.dist < b.dist;
        }
        if (a.fra != b.fra){
            return a.fra < b.fra;
        }
        return a.til < b.til;
    });

    UnionFind uf(N);
    ll total_w = 0;
    int count = 0;

    for (auto &edge : edges){
        if (uf.union_(edge.fra, edge.til)){
            total_w += edge.dist;
            count++;
        }
        if (count == N - 1){
            break;
        }
    }

    if (count == N - 1){
        cout << total_w;
    } else {
        cout << "-1";
    }

    return 0;
}