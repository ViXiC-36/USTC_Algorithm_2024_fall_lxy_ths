
#include<iostream>
#include<vector>
#include<climits>
using namespace std;

struct node{
    int link[3] = {-1, -1, -1};
    int dist[3] = {-1, -1, -1};
};

void dfsOnce(const vector<node> &tree, vector<int> &dist_sum, int root, int curr, int from, int dist_traveled){
    dist_sum[root] += dist_traveled;
    for (int i = 0; i < 3; i++){
        if (tree[curr].link[i] == from) continue;
        if (tree[curr].link[i] == -1) break;
        dist_traveled += tree[curr].dist[i];
        dfsOnce(tree, dist_sum, root, tree[curr].link[i], curr, dist_traveled);
        dist_traveled -= tree[curr].dist[i];    
    }
}
    

int findMinDistanceSum(const vector<node> &tree, int n){
    int min_sum = INT_MAX;
    int centeroid = 0;
    vector<int> dist_sum(n, 0);
    for (int i = 0; i < n; i++)
        dfsOnce(tree, dist_sum, i, i, -1, 0);

    for (int i = 0; i < n; i++){
        if (dist_sum[i] < min_sum){
            min_sum = dist_sum[i];
            centeroid = i;
        }
    }
    return centeroid;
}

int main (){
    int n;
    cin >> n;
    vector<node> tree(n);
    for (int i = 0; i < n - 1; i++){
        int linkfrom, linkto, dist;
        cin >> linkfrom >> linkto >> dist;
        for (int j = 0; ; j++){
            if (tree[linkfrom - 1].link[j] == -1){
                tree[linkfrom - 1].link[j] = linkto - 1;
                tree[linkfrom - 1].dist[j] = dist;
                break;
            }
        }
        for (int j = 0; ; j++){
            if (tree[linkto - 1].link[j] == -1){
                tree[linkto - 1].link[j] = linkfrom - 1;
                tree[linkto - 1].dist[j] = dist;
                break;
            }
        }
    }
    int centeroid = 0;
    centeroid = findMinDistanceSum(tree, n);
    cout << centeroid + 1 << endl;
    return 0;
}