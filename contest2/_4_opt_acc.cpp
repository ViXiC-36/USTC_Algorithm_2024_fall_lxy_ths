#include <iostream>
#include <vector>
#include <climits>
using namespace std;
typedef long long ll;
// centroid decomposition
struct Node {
    vector<ll> links;
    vector<ll> dists;
};

void dfsInitial(const vector<Node>& tree, vector<ll>& subtree_size, vector<ll>& dist_sum, ll curr, ll parent) {
    subtree_size[curr] = 1;
    for (size_t i = 0; i < tree[curr].links.size(); ++i) {
        ll neighbor = tree[curr].links[i];
        ll distance = tree[curr].dists[i];
        if (neighbor == parent) continue;
        dfsInitial(tree, subtree_size, dist_sum, neighbor, curr);
        subtree_size[curr] += subtree_size[neighbor];
        dist_sum[curr] += dist_sum[neighbor] + subtree_size[neighbor] * distance;
    }
}

void reroot(const vector<Node>& tree, vector<ll>& subtree_size, vector<ll>& dist_sum, ll curr, ll parent, ll& min_sum, ll& centroid) {
    if (dist_sum[curr] < min_sum) {
        min_sum = dist_sum[curr];
        centroid = curr;
    }
    for (size_t i = 0; i < tree[curr].links.size(); ++i) {
        ll neighbor = tree[curr].links[i];
        ll distance = tree[curr].dists[i];
        if (neighbor == parent) continue;
        // Reroot to neighbor
        dist_sum[neighbor] = dist_sum[curr] - subtree_size[neighbor] * distance + (subtree_size.size() - subtree_size[neighbor]) * distance;
        reroot(tree, subtree_size, dist_sum, neighbor, curr, min_sum, centroid);
    }
}

ll findMinDistanceSum(const vector<Node>& tree, ll n) {
    vector<ll> dist_sum(n, 0);
    vector<ll> subtree_size(n, 0);
    // Initial DFS from node 0
    dfsInitial(tree, subtree_size, dist_sum, 0, -1);
    ll min_sum = LLONG_MAX;
    ll centroid = 0;
    // Rerooting to find the centroid
    reroot(tree, subtree_size, dist_sum, 0, -1, min_sum, centroid);
    return centroid;
}

int main() {
    ll n;
    cin >> n;
    vector<Node> tree(n);
    for (ll i = 0; i < n - 1; ++i) {
        ll link_from, link_to, dist;
        cin >> link_from >> link_to >> dist;
        link_from--;
        link_to--;
        tree[link_from].links.push_back(link_to);
        tree[link_from].dists.push_back(dist);
        tree[link_to].links.push_back(link_from);
        tree[link_to].dists.push_back(dist);
    }
    ll centroid = findMinDistanceSum(tree, n);
    cout << centroid + 1 << endl;
    return 0;
}
