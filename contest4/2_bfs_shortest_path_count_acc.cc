/*
 * Input:
 * The first line contains two integers N and M, representing the number of vertices and edges, respectively.
 * The next M lines each contain two integers a and b, representing an unweighted edge between vertex a and vertex b.
 *
 * Output:
 * For each vertex i from 2 to N, the number of shortest paths from vertex 1 to vertex i, modulo 1e9 + 7.
 * If a vertex is unreachable from vertex 1, the output for that vertex is 0.
 *
 * Purpose:
 * This program counts the number of shortest paths from a given source vertex (vertex 1) to all other vertices
 * in an unweighted graph.
 *
 * Algorithm:
 * Breadth-First Search (BFS) for counting shortest paths.
 *
 * Brief Explanation:
 * This algorithm uses Breadth-First Search (BFS) to find the shortest paths and count them simultaneously.
 * BFS is suitable for finding shortest paths in unweighted graphs because it explores the graph layer by layer.
 * 1. Initialize `dist_fra_1_til` array to store the shortest distance from the source (vertex 1) to every other vertex.
 *    Initialize `cnt_ways` array to store the number of shortest paths from the source to every other vertex.
 * 2. Start a BFS from the source vertex (1). The distance to the source is 0, and there is one shortest path (of length 0) to itself.
 * 3. When exploring the graph, if we encounter a vertex `v` for the first time (i.e., `dist_fra_1_til[v]` is -1),
 *    its shortest distance is `dist_fra_1_til[u] + 1` (where `u` is the current vertex), and the number of shortest paths to `v`
 *    is the same as the number of shortest paths to `u`.
 * 4. If we find a vertex `v` that has already been visited, but we reach it through a path of the same shortest length
 *    (i.e., `dist_fra_1_til[v] == dist_fra_1_til[u] + 1`), it means we have found another shortest path to `v`.
 *    In this case, we update the count of shortest paths to `v` by adding the number of shortest paths to `u`.
 * 5. The process continues until all reachable vertices are visited.
 */
#include <iostream>
#include <vector>
#include <queue>

typedef long long ll;
const int MOD = 1e9 + 7;
using namespace std;

int main(){
    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N + 1, vector<int>());
    for (int i = 0; i < M; i++){
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<ll> dist_fra_1_til(N + 1, -1); // ? from 1 to i
    vector<ll> cnt_ways(N + 1, 0);

    // ! BFS
    queue<int> q;
    dist_fra_1_til[1] = 0; // ? from 1 to 1
    cnt_ways[1] = 1;
    q.push(1);

    while (!q.empty()){
        int u = q.front();
        q.pop();

        for (auto &v : adj[u]){
            if (dist_fra_1_til[v] == -1){ 
                // ! If not visited
                dist_fra_1_til[v] = dist_fra_1_til[u] + 1;
                cnt_ways[v] = cnt_ways[u];  
                q.push(v);
            }
            else if (dist_fra_1_til[v] == dist_fra_1_til[u] + 1){ 
                // ! a new shortest path
                cnt_ways[v] = (cnt_ways[v] + cnt_ways[u]) % MOD;
            }
        }
    }

    for (int i = 2; i <= N; i++){
        if (dist_fra_1_til[i] == -1){
            cout << 0 << endl;
        } else {
            cout << cnt_ways[i] << endl;
        }
    }

    return 0;
}