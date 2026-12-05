#include <bits/stdc++.h>
using namespace std;

// Binary Search + Inclusion-Exclusion Principle

/// Let V=2×10^9
///   be the upper bound of the binary search, and let C=max(a,b,c), where a, b, and c are the given divisors.
///
/// Time complexity: O(logV+logC).
///
/// Precomputing the four least common multiples takes O(logC) time using the Euclidean algorithm. The binary search performs O(logV) iterations, each of which computes f(x) using a constant number of integer arithmetic operations.
///
/// Space complexity: O(1).
///
/// We only need a constant number of variables to store the least common multiples and the binary search boundaries
long long getLcm(long long x, long long y)
{
    return (x / __gcd(x, y)) * y;
}

int nthUglyNumber(int n, int a, int b, int c)
{
    // Precompute four LCMs so each evaluation of f(x) takes O(1) time.
    long long lab = getLcm(a, b);
    long long lac = getLcm(a, c);
    long long lbc = getLcm(b, c);
    long long labc = getLcm(lab, c);

    // Inclusion-exclusion: count the ugly numbers in [1, x].
    auto countUgly = [&](long long x) -> long long
    {
        return x / a + x / b + x / c - x / lab - x / lac - x / lbc +
               x / labc;
    };

    // Binary search for the smallest x with f(x) >= n, the n-th ugly
    // number.
    long long lo = 1, hi = 2000000000LL;
    while (lo < hi)
    {
        long long mid = lo + (hi - lo) / 2;
        if (countUgly(mid) >= n)
        {
            hi = mid;
        }
        else
        {
            lo = mid + 1;
        }
    }
    return (int)lo;
}

int main()
{
    int n = 3, a = 2, b = 3, c = 5;
    cout << nthUglyNumber(n, a, b, c) << endl; // Output: 4

    return 0;
}