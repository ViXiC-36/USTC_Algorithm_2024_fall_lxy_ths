#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll MOD = 1e9 + 7;
struct demo{
    vector<ll> magic;
    bool moved = false;
    ll moved_to;
};
vector<demo> demos;

void sweatTour(ll xcx, ll sivan){
    ll host = min(xcx, sivan);
    ll guest = max(xcx, sivan);
    if (demos[host].moved){
        ll moved_to = demos[host].moved_to;
        demos[moved_to].magic.push_back(guest);
        demos[guest].moved_to = moved_to;
    } else if (!demos[host].moved){
        demos[host].magic.push_back(guest);
        demos[guest].moved_to = host;
    }
    demos[guest].moved = true;
}

ll getOil(ll sophie){
    ll oil = 1;
    ll studio = sophie;
    if (demos[sophie].moved)
        studio = demos[sophie].moved_to;
    for (ll demo : demos[studio].magic)
        oil *= demo;
    oil = oil % MOD;
    return oil;
} 



int main(){  
    ll n, m;
    cin >> n >> m;
    demos.resize(n + 1);
    for (int i = 1; i <= n; i++){
        ll _;
        cin >> _;
        demos[i].magic.push_back(_);
    }
    
    for (int i = 0; i < m; i++){
        int op;
        cin >> op;
        if (op == 1){
            ll xcx, sivan;
            cin >> xcx >> sivan;
            sweatTour(xcx, sivan);
        } else if (op == 2) {
            ll sophie;
            cin >> sophie;
            ll oil = getOil(sophie);
            cout << oil << endl;
        } else if (op == 3){
            ll musikk, engel;
            cin >> musikk >> engel;
            // permeAte(musikk, engel);
        }
    }
    return 0;
}