// btm-up dp
#include<iostream>
#include<vector>
#include<algorithm>
#include<climits>

using namespace std;

int minMrgeCost (int n, vector<int>& candies){
    vector<vector<int>> sum(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++){
        sum[i][i] = candies[i];
        for (int j = i + 1; j < n; j++)
            sum[i][j] = sum[i][j - 1] + candies[j];
    }

    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int len = 2; len <= n; len++){
        for (int i = 0; i < n - len + 1; i++){
            int j = i + len - 1; // upper bound
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; k++){
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j] + sum[i][j]);
            }
        }
    }
    return dp[0][n - 1];
}

int main (){
    int n;
    cin >> n;
    vector<int> candies(n);
    for (int i = 0; i < n; i++)
        cin >> candies[i];
    
    int minCost = 0;
    minCost = minMrgeCost(n, candies);
    cout << minCost << endl;
    return 0;
}