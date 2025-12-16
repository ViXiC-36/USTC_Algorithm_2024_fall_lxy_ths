#include<iostream>
#include<vector>
#include<climits>
using namespace std;
typedef long long ll;

struct node{
    ll link[3] = {-1, -1, -1};
    ll dist[3] = {-1, -1, -1};
    // number of children in the subbranch of each link
    ll size[3] = {0, 0, 0};
};

void dfsOnce(vector<node> &tree, vector<ll> &dist_sum, 
            int root, int curr, int lnk_ndx_de_root, int from, 
            ll dist_traveled, ll node_traveled){
    dist_sum[root] += dist_traveled;
    for (int i = 0; i < 3; i++){
        if (tree[curr].link[i] == from) {
            if (curr != root)
                tree[root].size[lnk_ndx_de_root] += 1;    
            continue;
        }
        if (tree[curr].link[i] == -1) break;
        dist_traveled += tree[curr].dist[i];
        node_traveled += 1;
        if (curr == root)
            lnk_ndx_de_root = i;
        dfsOnce(tree, dist_sum, 
                root, tree[curr].link[i], lnk_ndx_de_root, curr, 
                dist_traveled, node_traveled);
        dist_traveled -= tree[curr].dist[i];  
        node_traveled -= 1;  
    }
}

int findMinDistanceSum(vector<node> &tree, int n){
    vector<ll> dist_sum(n, 0);
    dfsOnce(tree, dist_sum, 
        0, 0, 0, -1, 
        0, 0);

    

    ll min_sum = LLONG_MAX;
    int centeroid = 0;
    for (int i = 0; i < n; i++){
        if (dist_sum[i] < min_sum){
            min_sum = dist_sum[i];
            centeroid = i;
        }
    }
    return centeroid;
}

int main(){
    int n;
    cin >> n;
    vector<node> tree(n);
    for (int i = 0; i < n - 1; i++){
        ll linkfrom, linkto, dist;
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