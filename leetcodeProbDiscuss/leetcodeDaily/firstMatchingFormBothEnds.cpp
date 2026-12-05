#include <bits/stdc++.h>
using namespace std;

/// Let n be the length of s.
///
/// Time complexity: O(n).
///
/// The loop runs at most (n/2) + 1 times, and each iteration performs O(1) work.
///
/// Space complexity: O(1).
int firstMatchingFormBothEnds(string s)
{
    int n = s.size();
    for (int i = 0; i < n / 2; ++i)
    {
        if (s[i] == s[n - i - 1])
        {
            return i; // Return the index of the first match
        }
    }
    return -1; // No matching characters found
}

int main()
{
    string s = "abcacbd";
    cout << firstMatchingFormBothEnds(s) << endl; // Output: 2

    return 0;
}