#include <iostream>
#include <vector>
#include <algorithm>
typedef long long ll;

using namespace std;

struct node{
    ll index;
    vector<ll> children;
    ll happy;
    ll dp0;
    ll dp1;
    bool visited = false;
};
vector<node> tree;

bool Is_Prime(ll n){
    if (n == 1) return false;
    for (ll i = 2; i * i <= n; i++){
        if (n % i == 0) return false;
    }
    return true;
}

void dfs(ll index){
    tree[index].visited = true;
    tree[index].dp0 = 0;
    tree[index].dp1 = tree[index].happy;

    for (ll child : tree[index].children){
        if (!tree[child].visited){
            dfs(child);
            if (Is_Prime(index) && Is_Prime(child)){
                tree[index].dp0 += tree[child].dp0;
                tree[index].dp1 += tree[child].dp1;
            } else {
                tree[index].dp0 += max(tree[child].dp0, tree[child].dp1);
                tree[index].dp1 += max(tree[child].dp0, tree[child].dp1);
            }
        }
    }
}

int main(){
    ll n;
    cin >> n;
    tree.resize(n + 1);
    for(ll i = 1; i <= n; i++) 
        cin >> tree[i].happy;   
    ll fra, til;
    for (ll i = 1; i < n; i++){
        cin >> fra >> til;
        tree[fra].children.push_back(til);
    }

    dfs(1);
    ll happiest = max(tree[1].dp0, tree[1].dp1);
    if (happiest < 0) happiest = 0;
    cout << happiest << endl;
    return 0;
}