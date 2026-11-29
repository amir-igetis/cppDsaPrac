#include <bits/stdc++.h>
using namespace std;

// Harmonic Series + Greedy

/// Let n be the length of the array items, and let M=max_ifactor_i ≤ n be the maximum factor value.
///
/// Time complexity: O(nlogn+MlogM).
///
/// Sorting the array by price takes O(nlogn) time, enumerating multiples according to the harmonic series takes O(MlogM) time, and the final greedy traversal takes O(n) time.
///
/// Space complexity: O(M+logn) or O(n).
///
/// The frequency array freq requires O(M) space. Sorting requires O(logn) auxiliary stack space in C++ and Rust, or up to O(n) auxiliary space in languages such as Python, Java, and JavaScript where Timsort is used.

int maximumSaleItems(vector<vector<int>> &items, int budget)
{
    sort(items.begin(), items.end(),
         [](const auto &a, const auto &b)
         { return a[1] < b[1]; });
    int mx = 0;
    for (const auto &item : items)
    {
        mx = max(mx, item[0]);
    }
    vector<int> freq(mx + 1, 0);
    for (const auto &item : items)
    {
        freq[item[0]]++;
    }
    for (int i = 1; i <= mx; i++)
    {
        if (freq[i] > 0)
        {
            for (int j = i * 2; j <= mx; j += i)
            {
                freq[i] += freq[j];
            }
        }
    }

    int mn = items[0][1];
    int ans = 0;
    for (const auto &item : items)
    {
        int factor = item[0], price = item[1];
        if (price - mn > mn)
        {
            break;
        }
        int cnt = freq[factor] - 1;
        int take = min(cnt, budget / price);
        ans += take * 2;
        budget -= take * price;
    }
    ans += budget / mn;
    return ans;
}

int main()
{
    vector<vector<int>> items = {{1, 6}, {2, 4}, {3, 5}};
    int budget = 19;
    cout << maximumSaleItems(items, budget) << endl;

    return 0;
}