/*
* Input:
*   - N: The number of items (integer).
*   - C: The maximum capacity of the knapsack (integer).
*   - Following N lines, each with:
*     - w: The weight of an item (integer).
*     - v: The value of an item (integer).
*
* Output:
*   - The maximum total value that can be obtained by selecting items such that their total weight does not exceed the knapsack's capacity.
*
* Purpose:
*   - To solve the 0/1 Knapsack problem, which is a classic optimization problem where you need to choose a subset of items, each with a weight and a value, to maximize the total value while staying within a given weight capacity.
*
* Algorithm Name:
*   - 0/1 Knapsack Problem (Dynamic Programming)
*
* Explanation of the algorithm:
*   - The 0/1 Knapsack problem is solved using dynamic programming. A 2D DP table `dp` is used, where `dp[i][w]` represents the maximum value that can be obtained using the first `i` items with a knapsack capacity of `w`.
*   - Initialization: `dp` table is initialized with zeros.
*   - Iteration:
*     - The outer loop iterates through each item `i` from 1 to `n` (number of items).
*     - The inner loop iterates through each possible weight `w` from 1 to `C` (knapsack capacity).
*   - Decision for each item:
*     - If the weight of the current item `weights[i-1]` is less than or equal to the current capacity `w`:
*       - `dp[i][w]` is the maximum of two possibilities:
*         1. Including the current item: `values[i-1]` (value of current item) + `dp[i-1][w - weights[i-1]]` (maximum value from previous items with remaining capacity).
*         2. Excluding the current item: `dp[i-1][w]` (maximum value from previous items with the same capacity).
*     - If the weight of the current item `weights[i-1]` is greater than the current capacity `w`:
*       - The current item cannot be included, so `dp[i][w]` is simply `dp[i-1][w]`.
*   - Result: The final answer is `dp[n][C]`, which represents the maximum value using all `n` items with the full capacity `C`.
*   - This approach ensures that each item is considered only once (0 or 1 time), and optimal substructure and overlapping subproblems are utilized.
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int knapsack(int C, vector<int> weights, vector<int> values, int n)
{
    vector<vector<int>> dp(n + 1, vector<int>(C + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= C; w++) {
            if (weights[i - 1] <= w) // if the current item can be included
                dp[i][w] = max(values[i - 1] + dp[i - 1][w - weights[i - 1]], 
                               dp[i - 1][w]);
            else // else directly copy the value from the previous row
                dp[i][w] = dp[i - 1][w];
        }
    }
    return dp[n][C];
}

int main()
{
    int C, N;
    cin >> N >> C;
    vector<int> weights;
    vector<int> values;
    for (int i = 0; i < N; i++) {
        int w, v;
        cin >> w >> v;
        weights.push_back(w);
        values.push_back(v);
    }
    cout << knapsack(C, weights, values, N) << endl;
    return 0;
}