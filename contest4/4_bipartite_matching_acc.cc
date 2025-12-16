/*
 * Input:
 * The first line contains three integers N, M, and E, where N is the number of vertices in the left set,
 * M is the number of vertices in the right set, and E is the number of edges.
 * The next E lines each contain two integers x and y, representing an edge between vertex x in the left set
 * and vertex y in the right set.
 *
 * Output:
 * The size of the maximum matching in the bipartite graph.
 *
 * Purpose:
 * This program finds the maximum number of edges in a bipartite graph such that no two edges share a common vertex.
 *
 * Algorithm:
 * Augmenting Path Algorithm (using Depth-First Search) for Bipartite Matching.
 *
 * Brief Explanation:
 * This algorithm finds the maximum matching in a bipartite graph by repeatedly finding augmenting paths.
 * An augmenting path is a path in the graph that alternates between edges not in the matching and edges in the matching,
 * starting from an unmatched vertex in the left set and ending at an unmatched vertex in the right set.
 * 1. The graph is represented as a bipartite graph with a left set and a right set of vertices.
 * 2. The `match_of_Right` array stores the matching: `match_of_Right[v]` is the left vertex matched with the right vertex `v`.
 * 3. For each vertex `u` in the left set, a Depth-First Search (DFS) is performed to find an augmenting path starting from `u`.
 * 4. The `visited` array keeps track of the visited vertices in the right set during the current DFS to avoid cycles.
 * 5. The DFS explores neighbors `v` of `u`. If `v` is unmatched, or if we can find an augmenting path for the vertex currently matched with `v`,
 *    we can augment the matching. This means `u` gets matched with `v`, and the previous match of `v` (if any) is updated.
 * 6. If an augmenting path is found, the size of the matching is incremented.
 * 7. This process is repeated for all vertices in the left set.
 */
#include <iostream>
#include <vector>
#include <set>

using namespace std;
const int MAX_N = 501;
int N, M, E;
vector<vector<int>> adj(MAX_N, vector<int>());  // 左侧节点的邻接表
vector<int> match_of_Right(MAX_N, 0); // 右侧节点匹配的左侧节点
vector<bool> visited(MAX_N, false);

bool dfs(int u){
    for (auto &v : adj[u]){
        if (visited[v]) continue;
        visited[v] = true;
        // if v's match is none || is able to find another match for ("v's match" (a left node))
        if (match_of_Right[v] == 0 || dfs(match_of_Right[v])){
            // ! if the latter, release the match of v to allow u to match with v
            match_of_Right[v] = u;
            return true;
        }
    }
    return false;
}

int main(){
    cin >> N >> M >> E;
    vector<set<int>> tempadj(N + 1, set<int>());
    for (int i = 0; i <E; i++){
        int x, y;
        cin >> x >> y;
        tempadj[x].insert(y);
    }
    // ! into adj
    for (int u = 1; u <= N; u++){
        adj[u].assign(tempadj[u].begin(), tempadj[u].end());
    }

    // ! BODY 
    int result = 0;
    for (int u = 1; u <= N; u++){
        fill(visited.begin(), visited.end(), false);
        if (dfs(u)) result++;
    }

    cout << result << endl;
    return 0;
}