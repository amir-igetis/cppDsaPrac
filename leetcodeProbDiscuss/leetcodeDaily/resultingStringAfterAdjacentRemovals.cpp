#include <bits/stdc++.h>
using namespace std;

// Stack

/// Let n be the length of the input string s.
///
/// Time complexity: O(n).
///
/// Each character is pushed onto and popped from the stack at most once.
///
/// Space complexity: O(n).
///
/// In the worst case, all characters remain in the stack.
string resultingString(string s)
{
    string st;
    for (char c : s)
    {
        if (!st.empty())
        {
            int d = abs(st.back() - c);
            if (d == 1 || d == 25)
            {
                st.pop_back();
                continue;
            }
        }
        st.push_back(c);
    }
    return st;
}

int main()
{

    string s = "abc";
    cout << resultingString(s) << endl; // Output: "abc"

    return 0;
}