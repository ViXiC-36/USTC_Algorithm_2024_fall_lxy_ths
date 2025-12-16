#include <iostream>
#include <list>
using namespace std;
typedef long long ll;
const ll MOD = 1e9 + 7;
const ll MAXN = 1e6 + 1;
// 并查集
ll N, M;
ll pile_id[MAXN]; // where the element belongs to
ll product[MAXN];
ll a[MAXN];
ll degree[MAXN]; // number of elements in the pile

// For each pile, c'est a list of its elements
list<ll> elements[MAXN];
// For each element, c'est an iterator to its location in the list
list<ll>::iterator iterators[MAXN];

void exgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1, y = 0;
        return;
    }
    exgcd(b, a % b, y, x);
    y -= (a / b) * x;
}

ll inverse(ll a) {
    ll x, y;
    exgcd(a, MOD, x, y);
    x = (x % MOD + MOD) % MOD;  // ensure x is positive
    return x;
}

void unite(ll x, ll y) {
    ll pile_x = pile_id[x];
    ll pile_y = pile_id[y];
    if (pile_x == pile_y) return;

    if (degree[pile_x] < degree[pile_y]) { // smaller pile to the bigger pile
        for (ll z : elements[pile_x]) {
            pile_id[z] = pile_y;
            elements[pile_y].push_back(z);
            iterators[z] = --elements[pile_y].end();
        }
        product[pile_y] = product[pile_y] * product[pile_x] % MOD;
        degree[pile_y] += degree[pile_x];
        elements[pile_x].clear(); // clear the list
    } else {
        for (ll z : elements[pile_y]) {
            pile_id[z] = pile_x;
            elements[pile_x].push_back(z);
            iterators[z] = --elements[pile_x].end();
        }
        product[pile_x] = product[pile_x] * product[pile_y] % MOD;
        degree[pile_x] += degree[pile_y];
        elements[pile_y].clear();
    }
}

void move(ll x, ll y) {
    ll pile_x = pile_id[x];
    ll pile_y = pile_id[y];
    if (pile_x == pile_y) return;

    product[pile_x] = product[pile_x] * inverse(a[x]) % MOD;
    degree[pile_x] -= 1;
    elements[pile_x].erase(iterators[x]);

    pile_id[x] = pile_y;
    product[pile_y] = product[pile_y] * a[x] % MOD;
    degree[pile_y] += 1;
    elements[pile_y].push_back(x);
    iterators[x] = --elements[pile_y].end();
}

int main() {
    cin >> N >> M;
    for (ll i = 1; i <= N; ++i) {
        cin >> a[i];
        pile_id[i] = i;
        product[i] = a[i];
        degree[i] = 1;
        elements[i].push_back(i);
        iterators[i] = elements[i].begin();
    }

    for (ll i = 0; i < M; ++i) {
        ll op;
        cin >> op;
        if (op == 1) {
            ll x, y;
            cin >> x >> y;
            unite(x, y);
        } else if (op == 2) {
            ll x;
            cin >> x;
            ll pile_x = pile_id[x];
            cout << product[pile_x] % MOD << '\n';
        } else if (op == 3) {
            ll x, y;
            cin >> x >> y;
            move(x, y);
        }
    }

    return 0;
}
