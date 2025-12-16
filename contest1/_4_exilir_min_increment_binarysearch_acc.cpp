/*
 * @brief This program finds the minimum non-negative integer X to add to a total sum,
 *        such that a specific condition is met for more than half of the elements.
 * 
 * @input The first line contains an integer n.
 *        The second line contains n integers (a_i).
 * 
 * @output A single integer, the minimum required value X.
 * 
 * @effect The program finds the minimum integer X such that for more than n/2 elements,
 *         the inequality (sum(a_i) + X) / (2*n) > a_i holds true.
 * 
 * @algorithm Binary Search on the Answer
 * @brief The inequality (total + X) / (2n) > a_i can be transformed into X > 2n * a_i - total.
 * Let t_i = 2n * a_i - total. The problem is now to find the smallest X that is greater than at least n/2 + 1 of the t_i values.
 * This is equivalent to finding the (n/2 + 1)-th smallest element in the sorted array of t_i values.
 * The program uses binary search to efficiently find this value X. For a given `mid` value for X,
 * we can count how many `t_i` are smaller than `mid` in O(log n) time after sorting `t_i`,
 * allowing the binary search to find the optimal X efficiently.
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n; 
    vector<long long> ai(n);
    long long total = 0; 
    for (int i = 0; i < n; ++i) {
        cin >> ai[i]; 
        total += ai[i];   
    }

    long long N_times_2 = 2LL * n; // Precompute 2 * n for efficiency

    /*
    (total+X)/2n > a_i
    => X > 2n * a_i - total = t_i
    */
    vector<long long> ti(n);
    for (int i = 0; i < n; ++i) {
        ti[i] = N_times_2 * ai[i] - total;
    }

    sort(ti.begin(), ti.end());

    int target = n / 2 + 1;

    long long low = 0, high = 1e13;
    while (low < high) {
        long long mid = (low + high) / 2;
        // Count how many t_i are less than mid
        int f_mid = lower_bound(ti.begin(), ti.end(), mid) - ti.begin();
        if (f_mid >= target) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    int f_low = lower_bound(ti.begin(), ti.end(), low) - ti.begin();
    if (f_low >= target) {
        cout << low << endl;
    } else {
        cout << -1 << endl;
    }
    return 0;
}