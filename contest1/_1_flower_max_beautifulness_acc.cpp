/*
 * @brief This program finds the maximum beautifulness of a contiguous sequence of flowers.
 * 
 * @input The first line contains an integer n, the number of flowers.
 *        The second line contains n integers, representing the beautifulness of each flower.
 * 
 * @output A single integer representing the maximum beautifulness of any contiguous subsequence of flowers.
 * 
 * @effect This program solves the maximum subarray sum problem.
 * 
 * @algorithm Kadane's Algorithm
 * @brief Kadane's algorithm is a dynamic programming approach to find the maximum sum of a contiguous subarray.
 * It iterates through the array, and at each position, it calculates the maximum sum of a subarray ending at that position.
 * This is done by either extending the previous subarray or starting a new one at the current element.
 * The overall maximum sum is updated at each position.
 */
#include <iostream>
using namespace std;

int max(int a, int b){
    return (a > b) ? a : b;
}

int main(){
    int n; // number of flowers
    cin >> n;
    int beautifulness[n]; // array to store the beautifulness of each flower
    for(int i = 0; i < n; i++)
        cin >> beautifulness[i];
    
    int max_global = beautifulness[0];
    int max_current = beautifulness[0];
    for (int i = 1; i < n; i++){
        max_current = max(beautifulness[i], max_current + beautifulness[i]);
        max_global = max(max_global, max_current);
    }
    cout << max_global << endl;
}
