/**
 * @file _2_acc_kmp_string_search.cpp
 * @brief Finds all occurrences of a pattern string in a text string using the KMP algorithm.
 *
 * @input
 * The first line contains two integers, N and M, the lengths of the text and pattern strings.
 * The second line contains the text string S.
 * The third line contains the pattern string T.
 *
 * @output
 * The first line prints the total number of occurrences of T in S.
 * The second line prints the 0-indexed starting positions of each occurrence, separated by spaces.
 *
 * @algorithm
 * Knuth-Morris-Pratt (KMP) string searching algorithm.
 *
 * @explanation
 * The KMP algorithm is an efficient string searching algorithm that avoids re-comparing characters that have already been matched.
 * It achieves this by using a precomputed Longest Proper Prefix Suffix (LPS) array for the pattern.
 * The LPS array, `lps`, stores for each position `j` in the pattern, the length of the longest proper prefix of `pattern[0...j]` that is also a suffix of `pattern[0...j]`.
 * When a mismatch occurs between the text and pattern at `text[i]` and `pattern[j]`, the algorithm uses `lps[j-1]` to intelligently shift the pattern forward, avoiding unnecessary comparisons.
 */
#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<int> computeLPS(const string &pattern) {
    int m = pattern.size();
    vector<int> lps(m, 0);
    int len = 0; 
    int i = 1;
    while(i < m) {
        if(pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if(len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

vector<int> kmpSearch(const string &text, const string &pattern) {
    vector<int> positions;
    int n = text.size(), m = pattern.size();
    if(m == 0) return positions;  // 空串
    
    vector<int> lps = computeLPS(pattern);
    
    int i = 0;  
    int j = 0;  
    while(i < n) {
        if(text[i] == pattern[j]) {
            i++;
            j++;
        }
        if(j == m) {
            positions.push_back(i - m);
            j = lps[j - 1];
        } else if(i < n && text[i] != pattern[j]) {
            if(j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    return positions;
}

int main(){
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;
    
    vector<int> positions = kmpSearch(S, T);
    cout << positions.size() << "\n";
    for (int pos : positions) {
        cout << pos << " ";
    }
    cout << "\n";
    return 0;
}