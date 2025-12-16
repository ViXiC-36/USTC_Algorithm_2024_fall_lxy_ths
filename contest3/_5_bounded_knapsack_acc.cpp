/*
* Input:
*   - N: The number of distinct item types (integer).
*   - C: The maximum capacity of the knapsack (integer).
*   - Following N lines, each with:
*     - k: The count of available items of this type (integer).
*     - w: The weight of a single item of this type (integer).
*     - v: The value of a single item of this type (integer).
*
* Output:
*   - The maximum total value that can be obtained by selecting items such that their total weight does not exceed the knapsack's capacity, considering that each item type has a limited count.
*
* Purpose:
*   - To solve the Bounded Knapsack problem, where each item type has a specific quantity available, and the goal is to maximize the total value within a given weight capacity.
*
* Algorithm Name:
*   - Bounded Knapsack Problem (Dynamic Programming with Binary Splitting/Optimization)
*
* Explanation of the algorithm:
*   - The Bounded Knapsack problem is transformed into a 0/1 Knapsack problem using a technique called binary splitting or binary optimization.
*   - For each item type with `k` available items, instead of treating them as `k` individual items, they are broken down into a set of items with weights and values corresponding to powers of 2 (1, 2, 4, 8, ...).
*   - For example, if `k=13`, it's split into items representing counts of 1, 2, 4, and the remaining 6 (13 - 1 - 2 - 4 = 6). This is because any number from 1 to 13 can be formed by summing a subset of these binary-split items.
*   - This conversion allows us to use the standard 0/1 Knapsack dynamic programming approach.
*   - `weights` and `values` vectors are populated with these newly generated items.
*   - A 1D DP table `dp` is used, where `dp[j]` represents the maximum value that can be obtained with a knapsack capacity of `j`.
*   - The DP iteration is as follows:
*     - For each item (from the binary-split list):
*       - Iterate `j` from `C` down to the item's weight:
*         - `dp[j] = max(dp[j], dp[j - current_item_weight] + current_item_value)`.
*   - The backward iteration for `j` ensures that each item is considered only once (like in 0/1 knapsack), preventing multiple uses of the same physical item.
*   - The final answer is `dp[C]`.
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N, C;
    cin >> N >> C;
    vector<int> weights, values;
    for (int i = 0; i < N; i++) {
        int k, w, v;
        cin >> k >> w >> v;
        int count = k;
        for (int j = 1; count > 0; j *= 2) {
            int num = min(j, count);
            weights.push_back(w * num);
            values.push_back(v * num);
            count -= num;
        }
    }

    vector<int> dp(C + 1, 0);
    for (size_t i = 0; i < weights.size(); i++) {
        for (int j = C; j >= weights[i]; j--) {
            dp[j] = max(dp[j], dp[j - weights[i]] + values[i]);
        }
    }

    cout << dp[C] << endl;
    return 0;
}