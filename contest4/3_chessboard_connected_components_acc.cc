/*
 * Input:
 * The first line contains two integers N and M, where N is the size of the square board and M is the number of queries.
 * The next N lines each contain a string of N characters, representing the board. Each character is a color.
 * The next M lines each contain two integers x and y, representing the coordinates of a query cell.
 *
 * Output:
 * For each query (x, y), the size of the connected component of cells with different colors that the cell (x, y) belongs to.
 *
 * Purpose:
 * This program determines the size of connected components on a chessboard-like grid where cells are connected
 * if they are adjacent and have different colors.
 *
 * Algorithm:
 * Union-Find for finding connected components.
 *
 * Brief Explanation:
 * The program models the grid as a graph where each cell is a vertex.
 * An edge exists between two vertices if the corresponding cells are adjacent (horizontally or vertically)
 * and have different colors.
 * 1. A Union-Find data structure is used to keep track of the connected components.
 * 2. The grid is traversed, and for each cell, it checks its neighbors.
 * 3. If a cell and its neighbor have different colors, they are united into the same set using the `union_` operation
 *    of the Union-Find data structure.
 * 4. The `rank` in the Union-Find data structure is used to store the size of the component.
 * 5. For each query (x, y), the program finds the root of the set that the cell (x, y) belongs to using the `find` operation.
 * 6. The size of the component is then the rank of the root, which is printed as the output.
 */
#include <iostream>
#include <string>
#include <vector>

typedef long long ll;
using namespace std;

class UnionFind{
    public:
        vector<int> parent;
        vector<int> rank;
    
        UnionFind(int size) : parent(size), rank(size, 1){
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

        void union_(int x, int y){
            int rootX = find(x);
            int rootY = find(y);
            if (rootX == rootY){
                return ;
            }
            if (rank[rootX] < rank[rootY]){
                parent[rootX] = rootY;
                rank[rootY] += rank[rootX];
            } else {
                parent[rootY] = rootX;
                rank[rootX] += rank[rootY];
            }
        }
};

int main(){
    int N, M;
    cin >> N >> M;

    vector<string> board(N);
    for (int i = 0; i < N; i++){
        cin >> board[i];
    }

    UnionFind uf(N * N);
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    // ! link all the cells that are not the same
    for (int x = 0; x < N; x++){
        for (int y = 0; y < N; y++){
            char curr = board[x][y];
            for (int dir = 0; dir < 4; dir++){
                int nx = x + dx[dir];
                int ny = y + dy[dir];
                if (nx >= 0 && nx < N && ny >= 0 && ny < N){
                    char neighbor = board[nx][ny];
                    if (curr != neighbor){
                        int idx_gamel = x * N + y;
                        int idx_ny = nx * N + ny;
                        uf.union_(idx_gamel, idx_ny);
                    }
                }
            }
        }
    }

    for (int i = 0; i < M; i++){
        int x, y;
        cin >> x >> y;
        x--; y--;
        if (x < 0 || x >= N || y < 0 || y >= N){
            cout << "fy faen" << endl;
            continue;
        }
        int idx = x * N + y;

        int root = uf.find(idx);
        ll component_size = uf.rank[root];
        cout << component_size << endl;
    }
    return 0;
}