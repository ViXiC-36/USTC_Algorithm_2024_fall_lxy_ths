/**
 * @file _4_acc_largest_histogram_area_monotonic_stack.cc
 * @brief Calculates the largest rectangular area in a histogram.
 *
 * @input
 * The first line contains an integer N, the number of bars in the histogram.
 * The second line contains N integers, representing the heights of the bars.
 *
 * @output
 * A single integer representing the area of the largest rectangle in the histogram.
 *
 * @algorithm
 * Monotonic Stack.
 *
 * @explanation
 * This algorithm finds the largest rectangle in a histogram in linear time using a monotonic stack.
 * 1. Sentinel Values: The heights array is padded with a 0 at the beginning and end. These act as sentinels to ensure all bars in the original histogram are processed and popped from the stack at the end.
 * 2. Monotonic Increasing Stack: A stack is used to store the indices of the bars in an increasing order of their heights. 
 * 3. Processing: We iterate through the bars (including the right sentinel). 
 *    - If the current bar's height is greater than or equal to the height of the bar at the stack's top, we push the current bar's index onto the stack.
 *    - If the current bar's height is less than the height of the bar at the stack's top, it means the bar at the top of the stack cannot extend any further to the right. We pop the stack. The popped bar's height is `h[topIndex]`. Its width is the distance between the current index `i` and the index of the new top of the stack (`s.top()`), which is `i - s.top() - 1`. We calculate this area and update our maximum area found so far. We repeat this while the stack is not empty and the condition holds.
 * The final answer is the maximum area calculated during this process.
 */
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int main(){
    int N;
    cin >> N;
    vector<int> height(N);
    for (int i = 0; i < N; i++)
        cin >> height[i];

    vector<int> h;
    h.push_back(0);
    for (int i = 0; i < N; i++){
        h.push_back(height[i]);
    }
    h.push_back(0);
    // 现在下标从 0 到 N+1

    int ans = 0;
    stack<int> s;
    // 遍历
    for (std::vector<int>::size_type i = 0; i < h.size(); i++){
        while (!s.empty() && h[i] < h[s.top()]){
            int topIndex = s.top();
            s.pop();
            int width = i - s.top() - 1;
            ans = max(ans, h[topIndex] * width);
        }
        s.push(i);
    }

    cout << ans << "\n";
    return 0;
}
