#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;
const ll MOD = 1e9 + 7;
const ll MAXN = 1000005;

ll N, M;
vector<ll> parent;
vector<ll> sizee;
vector<ll> product;
vector<ll> a;

ll inverse(ll a, ll b = MOD)
{
    ll ans = 1;
    ll p = b - 2;
    a = (a % p + p) % p;
    for (; b; b >>= 1) {
        if (b & 1)
            ans = (a * ans) % p;
        a = (a * a) % p;
    }
    return ans;
}

ll find(ll x)
{
    while (x != parent[x]) {
        x = parent[x];
    }
    return x;
}

void unite(ll x, ll y)
{
    ll root_x = find(x);
    ll root_y = find(y);
    if (root_x == root_y)
        return;

    if (sizee[root_x] < sizee[root_y]) {
        parent[root_x] = root_y;
        sizee[root_y] += sizee[root_x];
        product[root_y] = (product[root_y] * product[root_x]) % MOD;
    } else {
        parent[root_y] = root_x;
        sizee[root_x] += sizee[root_y];
        product[root_x] = (product[root_x] * product[root_y]) % MOD;
    }
}

void move(ll x, ll y)
{
    ll root_x = find(x);
    ll root_y = find(y);
    if (root_x == root_y)
        return;

    product[root_x] = product[root_x] * inverse(a[x]) % MOD;
    sizee[root_x] -= 1;
    parent[x] = root_y; 
    product[root_y] = (product[root_y] * a[x]) % MOD;
    sizee[root_y] += 1;
}

int main()
{
    cin >> N >> M;
    parent.resize(N + 1);
    sizee.resize(N + 1);
    product.resize(N + 1);
    a.resize(N + 1);
    for (ll i = 1; i <= N; ++i) {
        int value;
        cin >> value;
        parent[i] = i;
        sizee[i] = 1;
        product[i] = value;
        a[i] = value;
    }

    for (ll i = 0; i < M; ++i) {
        ll op;
        cin >> op;
        if (op == 1) {
            ll u, v;
            cin >> u >> v;
            unite(u, v);
        } else if (op == 2) {
            ll u;
            cin >> u;
            ll root_u = find(u);
            cout << product[root_u] % MOD << '\n';
        } else if (op == 3) {
            ll u, v;
            cin >> u >> v;
            move(u, v);
        }
    }

    return 0;
}
