/**
 * @file _3_acc_manacher_longest_palindrome.cc
 * @brief Finds the length of the longest palindromic substring using Manacher's algorithm.
 *
 * @input
 * The first line contains an integer N, the length of the string.
 * The second line contains the string S.
 *
 * @output
 * A single integer representing the length of the longest palindromic substring in S.
 *
 * @algorithm
 * Manacher's Algorithm.
 *
 * @explanation
 * Manacher's algorithm finds the longest palindromic substring in linear time. 
 * 1. Pre-processing: The input string is transformed by inserting a special character (e.g., '#') between each character and at the ends (e.g., "aba" -> "#a#b#a#"). This ensures that all palindromes, whether of odd or even length in the original string, become odd-length palindromes in the new string, simplifying the logic.
 * 2. Palindrome Radii Array (p): An array `p` is maintained, where `p[i]` stores the radius of the palindrome centered at `str[i]`. The length of the palindrome is `2*p[i] + 1` in the transformed string, which corresponds to a length of `p[i]` in the original string.
 * 3. Optimization: The algorithm maintains a `Center` and a `Rbound` (the right boundary of the palindrome centered at `Center`). When calculating `p[i]`, if `i` is within the current `Rbound`, we can initialize `p[i]` using the value of its mirror position (`2*Center - i`), which avoids redundant character comparisons.
 * The maximum value in the `p` array is the length of the longest palindromic substring in the original string.
 */
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

//!转换为预处理后的新字符串"#a#b#c#..."，便于统一处理奇偶长度回文串
string preProcess(const string &s) {
    string str = "#";
    for (char c : s) {
        str.push_back(c);
        str.push_back('#');
    }
    return str;
}

int longestPalindromeLength(const string &s) {
    // 预处理，避免奇偶讨论
    string str = preProcess(s);
    int n = str.size();
    vector<int> p(n, 0); // p[i] 表示以 str[i] 为中心的回文半径
    int Center = 0, Rbound = 0; 
    int maxLen = 0;
    
    for (int i = 0; i < n; i++) {
        // i’：i 关于Center对称
        int mirror = 2 * Center - i;
        if (i < Rbound)
            p[i] = min(Rbound - i, p[mirror]);
        else
            p[i] = 0;
        
        while (i - p[i] - 1 >= 0 && i + p[i] + 1 < n && str[i - p[i] - 1] == str[i + p[i] + 1]) {
            p[i]++;
        }
        
        // update Center and Rbound
        if (i + p[i] > Rbound) {
            Center = i;
            Rbound = i + p[i];
        }
        
        maxLen = max(maxLen, p[i]);
    }

    return maxLen;
}

int main(){
    int N;
    cin >> N;
    string S;
    cin >> S;
    
    cout << longestPalindromeLength(S) << "\n";
    return 0;
}
