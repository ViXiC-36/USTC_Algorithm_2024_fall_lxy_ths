/**
 * @file _1_acc_bookshelf_knapsack_dp.cpp
 * @brief Solves the bookshelf magic value problem using dynamic programming.
 *
 * @input
 * The first line contains three integers: N, M, K.
 * - N: The number of bookshelves.
 * - M: The number of books on each shelf.
 * - K: The maximum total number of books that can be taken.
 * The next N lines each contain M integers, representing the magic value of each book on that shelf.
 *
 * @output
 * A single integer representing the maximum possible total magic value of the books taken.
 *
 * @algorithm
 * This program uses dynamic programming, specifically a variation of the grouped knapsack problem.
 *
 * @explanation
 * Let dp[i][j] be the maximum magic value that can be obtained by selecting books from the first 'i' shelves, with a total of 'j' books taken.
 * The state transition equation is:
 * dp[i][j] = max(dp[i][j], dp[i-1][j-k] + sum_of_first_k_books_on_shelf_i)
 * where 'k' is the number of books taken from the current shelf (from 0 to M).
 * We iterate through each shelf 'i', each possible total book count 'j', and each possible number of books 'k' to take from the current shelf.
 * The final answer is the value in dp[N][K].
 */
#include <iostream>
#include <vector>
#include <cstring>
#include <numeric>
using namespace std;

int main() {
    int N, M, K;
    cin >> N >> M >> K;

    vector<vector<int>> books(N, vector<int>(M));
    // dp[i][j] 表示前i层书架，取了j本书时的最大魔法值
    vector<vector<int>> dp(N + 1, vector<int>(K + 1, 0));

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            cin >> books[i][j];
        }
    }

    for (int i = 1; i <= N; ++i) {
    for (int j = 1; j <= K; ++j) {
    for (int k = 0; k <= min(j, M); ++k) { // 取当前层的0到M本书
        // ? zhuanyi fangcheng
        dp[i][j] = max(dp[i][j], dp[i - 1][j - k] + accumulate(books[i - 1].begin(), books[i - 1].begin() + k, 0));
    }}}

    cout << dp[N][K] << endl;
    return 0;
}
