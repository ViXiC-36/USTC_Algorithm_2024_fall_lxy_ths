/*
* Input:
*   - n: number of rows in the lawn (integer)
*   - m: number of columns in the lawn (integer)
*   - x: side length of the square submatrix (integer)
*   - lawn: a 2D vector representing the lawn, where each element is an integer value.
*
* Output:
*   - The maximum sum of elements within any square submatrix of size x*x in the given lawn.
*
* Purpose:
*   - To find the square submatrix with the largest sum within a given 2D matrix (lawn).
*
* Algorithm Name:
*   - 2D Prefix Sum (also known as 2D Fenwick Tree or 2D BIT for point updates, but here it's for range sum query)
*
* Explanation of the algorithm:
*   - The algorithm uses a 2D prefix sum array (rect) to efficiently calculate the sum of any rectangular submatrix.
*   - rect[i][j] stores the sum of all elements in the rectangle from (0, 0) to (i, j).
*   - This is calculated using the formula: rect[i][j] = lawn[i][j] + rect[i-1][j] + rect[i][j-1] - rect[i-1][j-1].
*   - Once the prefix sum array is built, the sum of any submatrix from (r1, c1) to (r2, c2) can be found in O(1) time using:
*     sum = rect[r2][c2] - rect[r1-1][c2] - rect[r2][c1-1] + rect[r1-1][c1-1].
*   - The code then iterates through all possible top-left corners of an x*x square submatrix and calculates its sum using the precomputed prefix sums.
*   - It keeps track of the maximum sum found.
*/
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;
typedef long long ll;
// two-dimensional range sum query
ll SquareTheLawn (const vector<vector<int>> lawn, int n, int m, int x){
    vector<vector<ll>> rect(n, vector<ll>(m)); // sum of all the elements in the rectangle from (0, 0) to (i, j)
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            rect[i][j] = lawn[i][j];
            if (i > 0) rect[i][j] += rect[i-1][j];
            if (j > 0) rect[i][j] += rect[i][j-1];
            if (i > 0 && j > 0) rect[i][j] -= rect[i-1][j-1];
        }
    }
    ll max_val = LLONG_MIN;
    ll cur_sum = LLONG_MIN;
    for (int i = x - 1; i < n; i++){
        for (int j = x - 1; j < m; j++){
            cur_sum = rect[i][j];
            if (i - x >= 0) cur_sum -= rect[i-x][j];
            if (j - x >= 0) cur_sum -= rect[i][j-x];
            if (i - x >= 0 && j - x >= 0) cur_sum += rect[i-x][j-x];
            max_val = max(max_val, cur_sum);
        }
    }
    return max_val;
}

int main (){
    int n, m, x;
    cin >> n >> n >> m >> x;
    vector<vector<int>> lawn(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> lawn[i][j];
        
    ll max_val;
    max_val = SquareTheLawn(lawn, n, m, x);
    cout << max_val << endl;
}