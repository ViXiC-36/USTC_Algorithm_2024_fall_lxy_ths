/*
* Input:
*   - N: The total length of the range to be covered (e.g., from 1 to N).
*   - M: The number of available intervals.
*   - M lines, each with two integers `tl` and `tr`, representing an interval `[tl, tr]`.
*
* Output:
*   - The minimum number of intervals required to cover the range `[1, N]`. Returns -1 if the range cannot be fully covered.
*
* Purpose:
*   - To find the minimum number of given intervals needed to cover a continuous range from 1 to N.
*
* Algorithm Name:
*   - Greedy Interval Covering Algorithm
*
* Explanation of the algorithm:
*   - The problem is transformed by mapping the original intervals `[tl, tr]` to `[N - tr + 1, N - tl + 1]`. This effectively reverses the intervals, allowing the standard greedy interval covering approach to be applied.
*   - The transformed intervals are stored in the `elfs` vector as `(start, end)` pairs.
*   - The `elfs` vector is then sorted by the start points of the intervals.
*   - The `Greedy` function implements the greedy strategy:
*     1. Initialize `curr_end` to 0 (representing the current covered point, starting from before 1).
*     2. Initialize `n_empl` (number of intervals used) to 0.
*     3. Iterate while `curr_end < N`:
*        a. Find the interval that starts at or before `curr_end + 1` and extends furthest.
*        b. If no such interval can extend the coverage (`max_reach` remains `curr_end`), then the range cannot be fully covered, and return -1.
*        c. Update `curr_end` to the `max_reach` found.
*        d. Increment `n_empl`.
*   - The algorithm ensures that at each step, it makes the locally optimal choice (selecting the interval that extends coverage the most) to achieve a globally optimal solution (minimum number of intervals).
*/
#include <iostream>
#include <vector>
#include <algorithm>
typedef long long ll;
using namespace std;
vector<pair<ll, ll>> elfs;

ll Greedy(ll N, ll M){
    ll curr_end = 0;
    ll max_reach = 0;
    ll idx = 0;
    ll n_empl = 0;
    while (curr_end < N){
        max_reach = curr_end;
        while (idx < M && elfs[idx].first <= curr_end + 1){
            if (elfs[idx].second > max_reach){
                max_reach = elfs[idx].second;
            }
            idx++;
        }
        if (max_reach == curr_end) return -1;
        curr_end = max_reach;
        n_empl++;
    }
    return n_empl;
}

int main(){
    ll N, M;
    cin >> N >> M;
    
    for (ll i = 0; i < M; i++){
        ll tl, tr;
        cin >> tl >> tr;
        ll t_start = N - tr + 1;
        ll t_end = N - tl + 1;
        elfs.push_back({t_start, t_end});
    }
    sort(elfs.begin(), elfs.end());
    
    ll n_empl = Greedy(N, M);
    cout << n_empl << endl;
    return 0;
}