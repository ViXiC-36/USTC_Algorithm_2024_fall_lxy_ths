/**
 * @file _5_acc_fibonacci_fast_doubling.cc
 * @brief Calculates the Nth Fibonacci number efficiently using the fast doubling method.
 *
 * @input
 * A single long long integer n.
 *
 * @output
 * The Nth Fibonacci number modulo 1,000,000,007.
 *
 * @algorithm
 * Fast Doubling method for Fibonacci numbers (a variant of matrix exponentiation).
 *
 * @explanation
 * This method computes Fibonacci numbers in O(log n) time. It is based on the following identities:
 * F(2n) = F(n) * [2*F(n+1) - F(n)]
 * F(2n+1) = F(n)^2 + F(n+1)^2
 * The function `fibPair(n)` recursively computes the pair {F(n), F(n+1)}.
 * - Base Case: If n is 0, it returns {F(0), F(1)} = {0, 1}.
 * - Recursive Step: It first calls `fibPair(n / 2)` to get {F(n/2), F(n/2 + 1)}. 
 *   Then, it uses the identities above to calculate {F(n), F(n+1)} from these values.
 *   If n is even, we need {F(2k), F(2k+1)} where k=n/2.
 *   If n is odd, we need {F(2k+1), F(2k+2)} where k=n/2.
 * All calculations are done modulo 1,000,000,007 to prevent overflow.
 */
#include <iostream>
using namespace std;

const long long MOD = 1000000007;

// 快速倍增法，返回一个 pair{F(n), F(n+1)}
pair<long long, long long> fibPair(long long n) {
    if(n == 0)
        return {0, 1};
    auto p = fibPair(n >> 1);
    long long a = p.first;   // F(n)
    long long b = p.second;  // F(n+1)
    long long c = (a * ((2 * b % MOD + MOD - a) % MOD)) % MOD; // F(2n) = F(n)*[2*F(n+1) - F(n)]
    long long d = ( (a * a) % MOD + (b * b) % MOD ) % MOD;        // F(2n+1) = F(n)^2 + F(n+1)^2
    if(n & 1)
        return {d, (c + d) % MOD};  // 若 n 为奇数，则 F(n) = d, F(n+1) = c+d
    else
        return {c, d};              // 否则 F(n) = c, F(n+1) = d
}

int main(){
    long long n;
    cin >> n;
    
    auto result = fibPair(n); 
    cout << result.first % MOD << "\n";
    return 0;
}
