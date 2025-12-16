/*
 * @brief This program calculates the number of ways a witch can split a sequence of length n.
 * 
 * @input A single integer n.
 * 
 * @output A single integer representing the number of ways to split the sequence.
 * 
 * @effect This program calculates the nth term of a Fibonacci-like sequence where dp[1] = 1 and dp[2] = 2.
 * 
 * @algorithm Dynamic Programming (Fibonacci Sequence)
 * @brief The problem can be broken down into smaller subproblems. The number of ways to split a sequence of length n, `dp[n]`,
 * is the sum of the number of ways to split a sequence of length n-1 (by adding a piece of size 1) and the number of ways
 * to split a sequence of length n-2 (by adding a piece of size 2). This recurrence relation, dp[i] = dp[i-1] + dp[i-2],
 * is the same as the Fibonacci sequence. The solution is built iteratively from the base cases.
 */
#include <iostream>
#include <vector>
using namespace std;

int split_ways(int n){
    vector<int> dp(n + 1, 0);
    dp[1] = 1;
    dp[2] = 2;

    for(int i = 3; i <= n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

int main(){
    int n;
    cin >> n;
    cout << split_ways(n) << endl;
    return 0;
}