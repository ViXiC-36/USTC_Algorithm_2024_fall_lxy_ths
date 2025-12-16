#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>
typedef long long ll;
using namespace std;

struct dsu {
    vector<ll> pa, size, sum;

    explicit dsu(ll size_)
        : pa(size_ * 2)
        , size(size_ * 2, 1)
        , sum(size_ * 2)
    {
        // size 与 sum 的前半段其实没有使用，只是为了让下标计算更简单
        iota(pa.begin(), pa.begin() + size_, size_);
        iota(pa.begin() + size_, pa.end(), size_);
        iota(sum.begin() + size_, sum.end(), 0);
    }

    void unite(ll x, ll y)
    {
        x = find(x), y = find(y);
        if (x == y)
            return;
        if (size[x] < size[y])
            swap(x, y);
        pa[y] = x;
        size[x] += size[y];
        sum[x] += sum[y];
    }

    void move(ll x, ll y)
    {
        auto fx = find(x), fy = find(y);
        if (fx == fy)
            return;
        pa[x] = fy;
        --size[fx], ++size[fy];
        sum[fx] -= x, sum[fy] += x;
    }

    ll find(ll x) { return pa[x] == x ? x : pa[x] = find(pa[x]); }
};

int main()
{
    ll n, m, op, x, y;
    cin >> n >> m;
    dsu dsu(n + 1);
    while (m--) {
        cin >> op;
        switch (op) {
        case 1:
            cin >> x >> y;
            dsu.unite(x, y);
            break;
        case 2:
            cin >> x;
            ll f;
            f = dsu.find(x);
            cout << f << '\n';
            break;
        case 3:
            cin >> x >> y;
            dsu.move(x, y);
            break;
        default:
            break;
        }
    }
    return 0;
}