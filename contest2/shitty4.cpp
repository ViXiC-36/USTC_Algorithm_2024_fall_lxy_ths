#include<iostream>
#include<vector>
using namespace std;

struct node{
    int p = -1;
    int dist_p = -1;
    vector<int> c;
    vector<int> dist_c;
};

void dfs(vector<node> &tree, 
        vector<int> &subtree_size, 
        vector<long long> &dist_sum,
        int curr, int parent, long long curr_sum){
    subtree_size[curr] = 1;
    dist_sum[curr] = curr_sum;
    for (int i = 0; i < int(tree[curr].c.size()); i++){
        int child = tree[curr].c[i];
        int dist = tree[curr].dist_c[i];
        if (child == parent) continue;
        dfs(tree, subtree_size, dist_sum, child, 
            curr, curr_sum + dist);
        subtree_size[curr] += subtree_size[child];
        dist_sum[curr] += dist_sum[child] + subtree_size[child] * dist;
    }
}

int findMinDistanceSum(vector<node> &tree, int n){
    long long min_sum = 0;
    vector<int> subtree_size(n, 0);
    vector<long long> dist_sum(n, 0);
    dfs(tree, subtree_size, dist_sum, 0, -1, 0);

    int centeroid = 0;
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
        tree[linkfrom - 1].c.push_back(linkto - 1);
        tree[linkfrom - 1].dist_c.push_back(dist);
        tree[linkto - 1].p = linkfrom - 1;
        tree[linkto - 1].dist_p = dist;
    }
    int centeroid = 0;
    centeroid = findMinDistanceSum(tree, n);
    cout << centeroid + 1 << endl;
    return 0;
}